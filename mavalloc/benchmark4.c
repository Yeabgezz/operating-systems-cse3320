# Query: 
# ContextLines: 1

#include "mavalloc.h"
#include "clock.h"
#include <stdio.h>

int main( int argc, char * argv[] )
{
    long start = clock();
    unsigned char* array [10000];

    //initializing the arena
    mavalloc_init(100000, BEST_FIT);

    //calling mavalloc_alloc function
    int i = 0;
    for (i = 0; i < 1000; i++)
    {
      array[i] = mavalloc_alloc(100);
    }

    //calling mavalloc_free function
    for (i = 0; i < 1000; i++)
    {
      mavalloc_free( array[i] );
    }

    //destroy the arena 
    for (i = 0; i < 1000; i++)
    {
      mavalloc_destroy( array[i] );
    }

    //calling size function of the arena 
    for (i = 0; i < 1000; i++)
    {
      mavalloc_size( array[i] );
    }
    
    char *ptr  = malloc(10000);
    char *ptr1 = malloc(10000);
    char *ptr2 = malloc(10000);
    char *ptr3 = malloc(10000);
    char *ptr4 = malloc(10000);
    char *ptr5 = malloc(10000);

    free(ptr);
    free(ptr2);
    free(ptr4);

    char *ptr6 = malloc(500);
    char *ptr7 = malloc(500);
    char *ptr8 = malloc(100);
    char *ptr9 = malloc(10);

    free(ptr8);

    long stop = clock();

  return 0;
}