#include<stdio.h>
#include<stdint.h>
#include<string.h>
#include<stdlib.h>
#include "database.h"
#include "pager.h"
#define TEST_FILE "test_pager.dat"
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
	CHECK(pager!=NULL,"Pager opens a new Database");
	unsigned char *page=get_page(pager,1);
	CHECK(page!=NULL,"New Page allocation");
	const char test_data[]="MiniDB Pager Test";
	memcpy(page,test_data,sizeof(test_data));
	pager_mark_dirty(pager,1);
	
	CHECK(pager_flush(pager,1),"Writing page to Disk");
	CHECK(pager_flush(pager,1),"Flushing a clean page succeeds");
	CHECK(pager_close(pager,1),"Closing Pager");
	
	pager=pager_open(TEST_FILE);
	CHECK(pager!=NULL,"Reopening existing database");
	page=get_page(pager,1);
	CHECK(page!=NULL,"Reading existing page");
	CHECK(strcmp((char *)page,test_data)==0,"Verifying stored page data");
	CHECK(get_page(pager,5)==NULL,"Page beyond end is rejected");
	CHECK(pager_close(pager),"Closing Reopened Pager");
	remove(TEST_FILE);
	printf("\nAll pager tests completed.\n");
	return 0;
}
