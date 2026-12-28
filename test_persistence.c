#include<stdio.h>
#include<stdint.h>
#include<string.h>
#include<stdlib.h>
#include "database.h"
#include "pager.h"
#define TEST_FILE "test_persistence.dat"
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
	CHECK(pager!=NULL,"Creating Database");
	
	unsigned char *header=get_page(pager,0);
	CHECK(header!=NULL,"Accessing header");
	
	memset(header,0,PAGE_SIZE);
	int32_t version=VERSION;
	int32_t count=1;
	
	memcpy(header,MAGIC,4);
	memcpy(header+VERSION_OFFSET,&version,sizeof(version));
	memcpy(header+COUNT_OFFSET,&count,sizeof(count));
	pager_mark_dirty(pager,0);
	
	unsigned char *page=get_page(pager,1);
	CHECK(page!=NULL,"Allocating data page");
	Student original={101,22,95.5f,0,"TestStudent"};
	memcpy(page,&original,sizeof(Student));
	pager_mark_dirty(pager,1);
	
	CHECK(pager_close(pager),"Closing database after insertion");
	pager=pager_open(TEST_FILE);
	CHECL(pager!=NULL,"Reopening database");
	header=get_page(pager,0);
	CHECK(header!=NULL,"Reading database haeder");
	
	int32_t stored_version;
	int32_t stored_count;
	memcpy(&stored_version,header+VERSION_OFFSET,sizeof(int32_t));
	memcpy(&stored_count,header+COUNT_OFFSET,sizeof(int32_t));
	
	CHECK(memcmp(header,MAGIC,4)==0,"Checking Magic number");
	CHECK(stored_version==VERSION,"Checking database version");
	CHECK(stored_count=1,"Checking stored record count");
	
	page=get_page(pager,1);
	CHECK(page!=NULL,"Reading stored Record");
	
	Student recovered;
	memcpy(&recovered,page,sizeof(Student));
	CHECK(recovered.id==original.id,"Checking Student ID");
	CHECK(strcmp(recovered.name,original.name)==0,"Checking Student Name");
	CHECK(recovered.age==original.age,"Checking Students age");
	CHECK(recovered.marks==original.marks,"Checking Students marks");
	CHECK(recovered.is_deleted==0,"Checking Deletion Status");
	
	CHECK(pager_close(pager),"Closing Reopened Database");
	remove(TEST_FILE);
	printf("\nAll persistence test completed.\n");
	return 0;
}