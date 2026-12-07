// Yeabsra Gebremeskel
// 

// The MIT License (MIT)
//
// Copyright (c) 2016 Trevor Bakker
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
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
// THE SOFTWARE.

#define _GNU_SOURCE

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <signal.h>

// Create a array list to store the commands -----------------------------------------------------
char *commandlist[15];

// Create a array list to store the pids ---------------------------------------------------------
pid_t pid_list[15];

#define WHITESPACE " \t\n"   // We want to split our command line up into tokens
                             // so we need to define what delimits our tokens.
                             // In this case  white space
                             // will separate the tokens on our command line
#define MAX_COMMAND_SIZE 255 // The maximum command-line size
#define MAX_NUM_ARGUMENTS 11 // Mav shell only supports four arguments

//------------------------------------------------------------------------------------------------
// a fuction to print the command ----------------------------------------------------------------
// This function is should to print the list of
// commands that were previouly used by the user
void Display_Commands(int count, char **commandlist)
{
    // As long as there is a command to be displayed
    // run  the loop until it get to count
    // we use 1 to make sure we have atleast 1 command to display
    for (int i = 0; i < count; i++)
    {
        if (commandlist[i] > 0)
        {
            printf("\t\t%d: %s", i, commandlist[i]);
        }
    }
    return;
}
// a fuction to print the pidshistory(Personal IDs)-----------------------------------------------
void Display_PIDS(int count, pid_t *pid_list)
{
    // As long as there is a PID to be displayed
    // run the loop until it get to count
    // we use 1 to make sure we have atleast 1 PID to display
    for (int i = 0; i < count; i++)
    {
        if ((int)pid_list[i] > 0)
        {
            printf("\t\t%d: %d\n", i, pid_list[i]);
        }
    }
    return;
}
// a function to add the command after usage -----------------------------------------------------
void Add_Command_to_List(char **commandlist, char *command, int count)
{

    int i = 0;
    int min_avaliable_space = count - 1;

	//Check to see whether any of the spots remain open
    //copy the command to the array allocate memory 
    //to the array element and copy the new command 
    for (i = 0; i < count; i++)
	{
		if (strcmp(commandlist[i]," ") == 0)
		{
			commandlist[i] = (char*)(malloc(MAX_COMMAND_SIZE));
			strcpy(commandlist[i], command);
			return;
		}
	}
    //If all of the command list's slots are taken. 
    //Revisit over the whole array, 
    //moving each element 1 up to make 
    //room for the instruction at the end.
	for (i = 0; i < min_avaliable_space - 1; i++)
	{
		strcpy(commandlist[i], commandlist[i + 1]);
	}
    //copy the new command to the end of the now-empty array
	strcpy(commandlist[i],command);
	return;

}
// a fuction to add the pids(Personal IDs)--------------------------------------------------------
void Add_PIDS_to_List(pid_t *pid_list, pid_t pid, int count)
{

	int i;
    int min_avaliable_space = count - 1;

    //Check to see whether any of the spots remain open
    //Once a spot is found then save thw PID in that spot
	for (i = 0; i < count; i++)
	{
		if ((int)pid_list[i] == 0)
		{
			pid_list[i] = pid;
			return;
		}
	}
    //If all of the PIDs list's slots are taken. 
    //Revisit over the whole array, 
    //moving each element 1 up to make 
    //room for the instruction at the end.

	for (i = 0; i < min_avaliable_space; i++)
	{
		pid_list[i] = pid_list[i+1];
	}
    //save the provided pid at the end of the list 
    //where we just made space for 
	pid_list[count - 1] = pid;
	return;

}
//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------

int main()
{
    int count = 0;
    char *command_string = (char *)malloc(MAX_COMMAND_SIZE);

    int i;
    for (i = 0; i < 15; i++)
    {
        commandlist[i] = (char *)malloc(255);
    }

    while (1)
    {
        // Print out the msh prompt
        printf("msh> ");

        // Read the command from the commandline.  The
        // maximum command that will be read is MAX_COMMAND_SIZE
        // This while command will wait here until the user
        // inputs something since fgets returns NULL when there
        // is no input
        while (!fgets(command_string, MAX_COMMAND_SIZE, stdin));

        if (command_string[0] == '\n')
        {
            continue;
        }
        
        strncpy(commandlist[count++], command_string, 255);
        if (count > 14)
        {
            count = 0;
        }

        /* Parse input */
        char *token[MAX_NUM_ARGUMENTS];
        int token_count = 0;

        // Pointer to point to the token
        // parsed by strsep
        char *argument_ptr;
        char *working_string = strdup(command_string);

        // we are going to move the working_string pointer so
        // keep track of its original value so we can deallocate
        // the correct amount at the end
        char *head_ptr = working_string;

        // Your shell shall support the history command which will list the 
        //last 15 commands entered by the user.
        // Typing !n, where n is a number between 0 and 14 will result in 
        //your shell re-running the nth command.
        // If the nth command does not exist then your shell will state 
        //“Command not in history.”.
        // The output shall be a list of numbers 1 through n and their commands,
        //each on a separate line, single spaced.

        if (command_string[0] == '!')
        {
            int index = atoi(&command_string[1]);
            // check if index is less than 14 and less than max command count
            // if it is then the command is not in history 
            // if its in between then copy that index numbers command to the current string  
            if ((index == 14) && (index < MAX_COMMAND_SIZE))
            {
                printf("Command not in history");
            }
            else
            {
            strcpy(working_string, commandlist[index]);
            }
        }

        // Tokenize the input strings with whitespace used as the delimiter
        while (((argument_ptr = strsep(&working_string, WHITESPACE)) != NULL) && 
            (token_count < MAX_NUM_ARGUMENTS))
        {
            token[token_count] = strndup(argument_ptr, MAX_COMMAND_SIZE);
            if (strlen(token[token_count]) == 0)
            {
                token[token_count] = NULL;
            }
            token_count++;
        }
        //----------------------------------------------------------------------------------------
        // if user input is exit or quit then exit
        if (strcmp(token[0], "exit") == 0 || (strcmp(token[0], "quit") == 0))
        {
            exit(0);
        }
        // for cd
        else if (strcmp(token[0], "cd") == 0)
        {
            // chdir -> pass a token [1]
            /// call commandstorage
            // from call code
            int ret = chdir(token[1]);
            if (ret != 0)
            {
                perror("msh: cd: ");
            }
        }
        // for history
        else if (strcmp(token[0], "history") == 0)
        {
            // Call Display commonads to diplay the history and then
            Display_Commands(count, commandlist);
        }
        // for list pids
        else if (strcmp(token[0], "listpids") == 0)
        {
            // call display pids to print the pids
            Display_PIDS(count, pid_list);
        }
        // fork and call exec
        else
        {
            // use from class example
            pid_t pid = fork();
            if (pid == -1)
            {
                // When fork() returns -1, an error happened.
                perror("fork failed: ");
                exit(EXIT_FAILURE);
            }
            else if (pid == 0)
            {
                // Requirement 8
                // call excevp from helpful examples
                int ret = execvp(token[0], &token[0]);
                if (ret == -1)
                {
                    printf("%s - Command not found\n", token[0]);
                }
                // exit the child
                exit(0);
            }
            // parent starts here
            else
            {
                // When fork() returns a positive number, we are in the parent
                // process and the return value is the PID of the newly created
                // child process.
                int status;
                // Force the parent process to wait until the child process
                // exits
                wait(NULL);

                // call to add pidshistory
                Add_PIDS_to_List (pid_list, pid, count);
            }
            free(head_ptr);
        }
    }
    // e2520ca2-76f3-90d6-0242ac120003
    return 0;
}