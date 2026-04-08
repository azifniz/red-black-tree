/*
NAME : Azif Nizam
BATCH : 25021A
REG NO : 25021A_008 
DATE : 4-2-2026

PROJECT NAME : RED BLACK TREE
DESCRIPTION : A command-line application developed in C that implements a Unix-like mini shell.
            The program reads user input, performs command parsing and tokenization, and executes
            built-in commands and external system commands. It supports foreground and background
            process execution, job control (jobs, fg, bg), and multi-stage command pipelines
            using inter-process communication through pipes.

            The project demonstrates Unix process management, signal handling (SIGINT, SIGTSTP,
            SIGCHLD), and system calls such as fork, execvp, and waitpid, with background and
            stopped processes tracked using a linked-list data structure. The design follows a
            modular approach with separate header and source files for input handling, command
            execution, signal processing, and job control to ensure clarity and maintainability.

*/

#include "rbt.h"
#include <stdio.h>

int main()
{
    tree_t *root = NULL;
    data_t data, min, max;
    int choice;
    char option;

    while (1)                                                                   // main menu loop
    {
        printf("\n1. Create / Insert");
        printf("\n2. Delete");
        printf("\n3. Search");
        printf("\n4. Find Maximum node in Tree");
        printf("\n5. Find Minimum node in Tree");
        printf("\n6. Delete Minimum node");
        printf("\n7. Delete Maximum node");
        printf("\n9. Exit");
        printf("\n\nEnter the choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:                                                             // insert
                do
                {
                    printf("Enter the element: ");
                    scanf("%d", &data);

                    printf("\nBefore Balancing Red Black Tree is:\n");
                    print_tree(root);

                    if (insert(&root, data) == SUCCESS)
                        printf("\nInsertion successful\n");
                    else
                    {
                        printf("\nInsertion failed (Duplicate value)\n");
                        printf("\nDo you want to continue (y/n): ");
                        scanf(" %c", &option);
                        break;
                    }

                    printf("\nNow Tree is balanced\n");
                    print_tree(root);

                    printf("\nDo you want to continue (y/n): ");
                    scanf(" %c", &option);

                } while (option == 'y' || option == 'Y');
                break;


            case 2:                                                                 //delete
                do
                {
                    printf("Enter the element to delete: ");
                    scanf("%d", &data);

                    if (delete(&root, data) == SUCCESS)
                        printf("Deletion successful\n");
                    else
                        printf("Data not found\n");

                    print_tree(root);

                    printf("\nDo you want to continue (y/n): ");
                    scanf(" %c", &option);

                } while (option == 'y' || option == 'Y');
                break;

            case 3:                                                                 //search
                printf("Enter the element to search: ");
                scanf("%d", &data);

                if (search(root, data) == SUCCESS)
                    printf("Element found\n");
                else
                    printf("Element not found\n");
                break;

            case 4:                                                                 //find max
                if (find_maximum(&root, &max) == SUCCESS)
                    printf("Maximum element: %d\n", max);
                else
                    printf("Tree is empty\n");
                break;

            case 5:                                                                 //find min
                if (find_minimum(&root, &min) == SUCCESS)
                    printf("Minimum element: %d\n", min);
                else
                    printf("Tree is empty\n");
                break;

            case 6:                                                                 //delete min
                if (delete_minimum(&root) == SUCCESS)
                    printf("Minimum deleted successfully\n");
                else
                    printf("Tree is empty\n");

                print_tree(root);
                break;

            case 7:                                                                 //delete max
                if (delete_maximum(&root) == SUCCESS)
                    printf("Maximum deleted successfully\n");
                else
                    printf("Tree is empty\n");

                print_tree(root);
                break;

            case 9:                                                                 //exit
                printf("Exiting program...\n");
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}
