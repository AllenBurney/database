#include<stdio.h>
#include<stdint.h>
#include<string.h>
#include<stdlib.h>
#include "database.h"
#include "pager.h"
#define TEST_FILE "test_records.dat"
#define CHECK(condition,message) \
	do { \
		if(!(condition)){\
			printf("Failed:%s\n",message);\
			return 1;\
		} \
		printf("Passed: %s\n",message);\
	} while(0)
int main(void){
	remove(TEST_FILE);
	Pager *pager=pager_open(TEST_FILE);
	CHECK(pager!=NULL,"Opening record Test database");
	
	unsigned char *header=get_page(pager,0);
	CHECK(header!=NULL,"Accessing Header page");
	memset(header,0,PAGE_SIZE);
	
	int32_t version=VERSION;
	int32_t count=2;
	
	memcpy(header,MAGIC,4);
	memcpy(header+VERSION_OFFSET, &version, sizeof(version));
	memcpy(header+COUNT_OFFSET,&count,sizeof(count));
	pager_mark_dirty(pager,0);
	
	Student students[2]={
		{1,21,87.0f,0,"Rahul"},
		{2,23,78.0f,0,"Rakesh"}
	};
	
	unsigned char *page=get_page(pager,1);
	CHECK(page!=NULL,"Accessing First data Page");
	
	memcpy(page,&students[0],sizeof(Student));
	memcpy(page+RECORD_SIZE,&students[1],sizeof(Student));
	pager_mark_dirty(pager,1);
	
	CHECK(pager_close(pager),"Saving student Records");
	pager=pager_open(TEST_FILE);
	CHECK(pager!=NULL,"Reopening record Database");
	page=get_page(pager,1);
	CHECK(page!=NULL,"Reading Student records");
	
	Student s1,s2;
	memcpy(&s1,page,sizeof(Student));
	memcpy(&s2,page+RECORD_SIZE,sizeof(Student));
	
	CHECK(s1.id==1 && strcmp(s1.name,"Rahul")==0,"Reading First Student");
	CHECK(s2.id==2 && strcmp(s2.name,"Rakesh")==0,"Reading Second Student");
	CHECK(s1.age==21 && s1.marks==87.0f,"Verifying First Student Fields");
	CHECK(s2.age==23 && s2.marks==78.0f,"Verifying Second Student Fields");
	
	//Deleting Student 1 with a tombstone and saving it
	s1.is_deleted=1;
	memcpy(page,&s1,sizeof(Student));
	pager_mark_dirty(pager,1);
	CHECK(pager_close(pager),"Saving Tombstone");
	
	//REopening and checking whether the tombstone reached the disk or not
	pager=pager_open(TEST_FILE);
	CHECK(pager!=NULL,"Reopening after Deletion");
	page=get_page(pager,1);
	CHECK(page!=NULL,"Reading page after delete");
	
	Student after1,after2;
	memcpy(&after1,page,sizeof(Student));
	memcpy(&after2,page+RECORD_SIZE,sizeof(Student));
	
	CHECK(after1.is_deleted==1,"Deleted flag persisted");
	CHECK(after1.id==1,"Deleted Record data still intact");
	CHECK(after2.is_deleted==0 && after2.id==2,"Neighbouring Record Unaffected");
	
	CHECK(pager_close(pager),"closing record test Database");
	remove(TEST_FILE);
	printf("\nAll record test completed.\n");
	return 0;
}