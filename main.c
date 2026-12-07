/*
 * main.c
 * 
 * Copyright 2026 Tomas Benik <tomasbenik@hotmail.com>
 * 
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 * 
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 * 
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston,
 * MA 02110-1301, USA.
 * 
 * 
 */


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
// shell gets input from the user
// reads it
// outputs it back to user

int main(int argc, char **argv)
{

        if (argc == 1)
        {
                printf("No command-line arguments passed.\n");
        }
        else
        {
                for (int i = 0; i < argc; i++)
                {
                        printf("Argument %d: %s\n", i, argv[i]);
                }
        }
        
        while(1)
        {
        
                char buf[1024];
                printf("$ ");
                fgets(buf, 1024, stdin);

                // trim new line char
                char *nl = strchr(buf, '\n');
                if (nl) *nl = '\0';

                // splite buf into args
                char *args[20];
                int nargs = 0;
        
                args[nargs] = strtok(buf, " ");
                while (args[nargs] != NULL)
                {
                        args[++nargs] = strtok(NULL, " ");
                }

                // handle blank lines
                if (args[0] == NULL) continue;

                // exit
                if (strcmp(args[0], "exit") == 0) exit(0);
        
                // execute command
                pid_t pid = fork();
        
                if (pid > 0) 
                {
                        // parent process
                        wait(NULL);
                }
                else
                {
                        // child process
                        execvp(args[0], args);
                }
        }       
                return 0;
}

// TODO
// Find if strtok should be replaced by strsep
