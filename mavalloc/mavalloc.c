// Yeabsra Gebremeskel 
//Athiya Manoj 1001843726



// The MIT License (MIT)
//
// Copyright (c) 2021, 2022 Trevor Bakker
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES UTA OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
// THE SOFTWARE.

#include "mavalloc.h"
#include <stdlib.h>
#include <stdio.h>

#define ALIGN4(s)      (((((s) - 1) >> 2) << 2) + 4)
#define MAX_LINKED_LIST_SIZE 10000

enum TYPE
{
  FREE ,
  In_Use

}type;

struct NODE
{
  size_t size;
  enum TYPE type;
  void *arena;
  int next;
  int previous;
};

struct NODE * NODE;
struct NODE * Linked_List[MAX_LINKED_LIST_SIZE];
struct NODE * Previous_node;
struct NODE * Current_node;
struct NODE * Remaining_node;
struct Node * Minimum_node_amount;
struct Node * Maximum_node_amount;

static void * global_arena = NULL;  
static enum ALGORITHM User_Choice_Algorithm;

int Remaining_size = 0;
int Number_of_nodes = 0;
int i = 0; 

// This function will use malloc to allocate a pool of memory that is size bytes big. If
// the size parameter is less than zero then return -1.  If allocation fails return -1.  If the
// allocation succeeds return 0.

// This is the only malloc() your code will call.
//  size must be 4-byte aligned.  You are provided a macro ALIGN4 to perform this
//  alignment. The second parameter will set which algorithm you will use to allocate memory from
//  your pool.  The enumerated value is:
                            // enum ALGORITHM
                            //{
                            // FIRST_FIT = 0,
                            // NEXT_FIT,
                            // BEST_FIT,
                            // WORST_FIT
                            //};

int mavalloc_init(size_t size, enum ALGORITHM algorithm) // what is the use of algorithm
{
  // initialize the linked list and set the first node
  for(i = 0; i <= MAX_LINKED_LIST_SIZE; i++)
  {
    Linked_List[i] -> size = ALIGN4(size);
    Linked_List[i]->type = FREE;    
    Linked_List[i]->arena = global_arena;
    Linked_List[i]->next = 0;
    Linked_List[i]->previous = 0;
  }
  // allocate the arena
  global_arena = malloc (ALIGN4(size)); 
  User_Choice_Algorithm = algorithm;
  
  if ((size < 0) || (global_arena == NULL))
  {
    return -1;
  }
  return 0;
}

// void *mavalloc_alloc( size_t size )
// This function will allocate size bytes from your preallocated memory arena using the
// heap allocation algorithm that was specified during mavalloc_init.  This function
// returns a pointer to the memory on success and NULL on failure.


void *mavalloc_alloc(size_t size)
{
  size_t Requested_size = ALIGN4(size);
  int Change_Previous_to_Next = NODE -> next;
  //Since NEXT_FIT uses the next avaliable space, we have to check and 
  //set it so that is does not go to the defaulf 
  
  if (User_Choice_Algorithm == NEXT_FIT)
  {
    NODE = Previous_node;
  }

  // This will locate the first available location for the NODE and set it there. 
  if (User_Choice_Algorithm == FIRST_FIT)
  {
    for(i = 0; i <= MAX_LINKED_LIST_SIZE; i++)
    {
      if ((Linked_List[i] -> size >= Requested_size) && (Linked_List[i] -> type == FREE))
      {
        Linked_List[i] -> type = In_Use;
        Linked_List[i] -> size = Requested_size;  
        Remaining_size = Linked_List[i] -> size - Requested_size;
        if (Remaining_size > 0)
        {
          // what do we do with the remaining size
          // insert new NODE with remaining size
          // create a new NODE with the size
          Remaining_node -> arena = NODE -> arena + size;
          Remaining_node -> type  = FREE;
          Remaining_node -> size  = Remaining_size;
          Remaining_node -> next  = Change_Previous_to_Next;
          NODE -> next = Remaining_node;

          printf("Remaining_node -> arena = %d", NODE -> arena + size);
          printf("Remaining_node -> type = %d", NODE -> type);
          printf("Remaining_node -> size = %p", NODE -> size);
          printf("Remaining_node -> next = %ld", NODE -> next);

        }

        Previous_node = NODE;
      }
      NODE = NODE -> next;
      //how to we return a void type when we return NODE->arena
      return ( void * ) NODE -> arena;
    }
  }
  
  //-----------------------------------------------------------------------------------------------
  //-----------------------------------------------------------------------------------------------
  //-----------------------------------------------------------------------------------------------
  else if (User_Choice_Algorithm== NEXT_FIT)      
  {
    struct NODE* Beginning_node = NODE;
    while( NODE )
    {
      if( NODE -> size >= Requested_size  && NODE -> type == FREE )
      {
        int Remaining_size = 0;
        Remaining_size = NODE -> size - Requested_size;
        NODE -> size =  Requested_size;
        NODE -> type  = In_Use;
  
        if(Remaining_size > 0)
        {
          struct NODE * Change_Previous_to_Next = NODE -> next;
          struct NODE * Remaining_node = ( struct NODE * ) malloc ( sizeof( struct NODE ));
  
          Remaining_node -> arena = NODE -> arena + size;
          Remaining_node -> type  = FREE;
          Remaining_node -> size  = Remaining_size;
          Remaining_node -> next  = Change_Previous_to_Next;

          NODE -> next = Remaining_node;
        }
        Previous_node = NODE;
        return ( void * ) NODE -> arena;
      }
      NODE = NODE -> next;
    }
    NODE = Linked_List;
  }
  //-----------------------------------------------------------------------------------------------
  //-----------------------------------------------------------------------------------------------
  //-----------------------------------------------------------------------------------------------
  else if (User_Choice_Algorithm == WORST_FIT)      
  {
    Maximum_node_amount = NODE;
    while(NODE)
    {
      NODE = NODE->next;
      if(NODE != NULL)
      {
        if((NODE->size > Maximum_node_amount->size) && (NODE->type == FREE))
        {
          Maximum_node_amount = NODE;
        }
      }
    }
    NODE = Maximum_node_amount;
    
    if(NODE -> size >= Requested_size && NODE->type == FREE)
    {
      int Remaining_size = 0;

      NODE -> type  = In_Use;
      Remaining_size = NODE -> size - Requested_size;
      NODE -> size =  Requested_size;

      if( Remaining_size > 0 )
      {
        struct Node * Change_Previous_to_Next = NODE -> next;

        Remaining_node -> arena = NODE -> arena + size;
        Remaining_node -> type  = FREE;
        Remaining_node -> size  = Remaining_size;
        Remaining_node -> next  = Change_Previous_to_Next;

        NODE -> next = Remaining_node;
      }
      Previous_node = NODE;
      return ( void * ) NODE -> arena;
    }
  }
  //-----------------------------------------------------------------------------------------------
  //-----------------------------------------------------------------------------------------------
  //-----------------------------------------------------------------------------------------------
  else if (User_Choice_Algorithm == BEST_FIT)      
 {
   Minimum_node_amount = NODE;
    while(NODE)
    {
      NODE = NODE -> next; 
      if(NODE != NULL)
      {
        if(Minimum_node_amount-> size > NODE->size && NODE->type == FREE)
        {
          Minimum_node_amount = NODE;
        }
      }
    }
    NODE = Minimum_node_amount;
    if(NODE -> size >= Requested_size && NODE->type == FREE)
    {
        int Remaining_size = 0;

        NODE -> type  = In_Use;
        Remaining_size = NODE -> size - Requested_size;
        NODE -> size =  Requested_size;

        if( Remaining_size > 0 )
        {
          struct Node * Change_Previous_to_Next = NODE -> next;

          Remaining_node -> arena = NODE -> arena + size;
          Remaining_node -> type  = FREE;
          Remaining_node -> size  = Remaining_size;
          Remaining_node -> next  = Change_Previous_to_Next;

          NODE -> next = Remaining_node;
        }
        Previous_node = NODE;
        return ( void * ) NODE -> arena;
    }
  }

  // only return NULL on failure
  return NULL; 
}

// This function will free the block pointed to by the pointer.  This function returns no
// value.  If there are two consecutive blocks free then combine (coalesce) them.  Do not
// call free( ) for this.  This should return the block back to your area.
void mavalloc_free(void * pointer)
{
  while (NODE)
  {
    if ((NODE->arena == pointer) && (NODE->type == FREE))
    {
      //If there are two consecutive blocks free then combine (coalesce) them.
    }
    else if (NODE->arena == pointer)
    {
      NODE->type = FREE;
      break;
    }
    NODE = NODE -> next;
  }
  return;
}

// This function will free the allocated arena and empty the linked list
// This is the only free() that your code will call.
void mavalloc_destroy()
{
  for(i = 0; i <= MAX_LINKED_LIST_SIZE; i++)
  {
    Linked_List[i] -> size = 0;
    Linked_List[i] -> type = FREE;    
    Linked_List[i] -> arena = global_arena;
    Linked_List[i] -> next = 0;
    Linked_List[i] -> previous = 0;
  }
  free(global_arena); 
  global_arena = NULL;
  return;
}

// This function will return the number of nodes in the memory area linked list.
int mavalloc_size()
{  
  for(i = 0; i <= MAX_LINKED_LIST_SIZE; i++)
  {
    if (Linked_List[i] -> type == In_Use)
    {
      Number_of_nodes++;    
    }
  }
  return Number_of_nodes;
} 
