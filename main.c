/*
DOCUMENTATION:

NAME       : VEERAMREDDIGARI SESHU KUMAR REDDY
ADMIN ID   : 2601_108
START DATE : 27/10/2026
END DATE   : 04/11/2026

INVERTED SEARCH:

Developed a C-based Inverted Search application that indexes words from multiple text files and enables efficient keyword-based searching 
using Hash Tables and Singly Linked Lists. The project demonstrates practical implementation of data structures, file handling, dynamic 
memory allocation, pointers, string manipulation, and modular programming in C.

KEY FEATURES:

* Validates input text files and database files.
* Creates an inverted index using a Hash Table with 27 indices.
* Extracts words from multiple text files.
* Stores each word along with its associated filenames.
* Maintains word frequency (word_count) for each file.
* Maintains the number of files containing each word (file_count).
* Searches for a given word and displays the associated filenames and word frequencies.
* Displays the complete database in a structured format.
* Saves the indexed database into a text file.
* Supports updating the existing database with additional files.
* Includes input validation and error handling.

DATA STRUCTURES USED:

* Hash Table – Organizes words based on their hash index.
* Main Node – Stores a unique word and its file count.
* Sub Node – Stores filenames and word frequencies.
* Singly Linked Lists – Maintains main nodes and subnodes dynamically and the stores the file names.

TECHNOLOGIES USED:

C | Hash Tables | Singly Linked Lists | File Handling | Dynamic Memory Allocation | Pointers | String Manipulation

USAGE:
ERROR : ./a.out : Invalid arguments

usage:

To create database:
./a.out file1.txt file2.txt

To create and display database:
./a.out file1.txt file2.txt

To search for a word:
Select Search option from the menu and enter the word.

To display database:
Select Display option from the menu.

To save database:
Select Save option from the menu and enter the .txt filename.

To update database:
Select Update option from the menu and enter the database filename.

SAMPLE OUTPUT:

INDEX   WORD       FILE COUNT   WORD COUNT      FILE NAME
0       apple      2            2               file1.txt               file2.txt       
1       banana     1            4               file1.txt       4
2       cat        2            5               file1.txt       2       file2.txt       


SEARCH RESULT:

Enter the word to search: apple

Word        : apple
File Count  : 2

File Name   : file1.txt
Word Count  : 3

File Name   : file2.txt
Word Count  : 2

*/
#include"common.h"

int main(int argc, char *argv[])
{
    //checking the arguments count
    if (argc == 1)
    {
        printf("INFO : No file is present\n");
        printf("USAGE:\n");
        printf("      Pass at least one .txt file\n");
        printf("      ./a.out file1.txt file2.txt\n");
        return 0;
    }
    // validate the command line arguments as well as printing 
    printf("Files:\n");
    for(int i=1;i<argc;i++)
    {
        if(file_validation_check(argv[i])==SUCCESS)
            printf("  %s\n",argv[i]);
    }
    // declaring the hash table with size of 27
    hash h_t[HASH_SIZE];
    // list creation
    file_list1 *head1 = NULL;
    file_list2 *head2=NULL;
    //indexing the index place with series order, link with NULL
    for (int i = 0; i < 27; i++)
    {
        h_t[i].idx = i;
        h_t[i].h_link = NULL;
    }
    int flag=0;
    int choice;
    do
    {
        // giving the the choices to select to perform specific operation
        printf("\n1. Create DATABASE\n");
        printf("2. Display DATABASE\n");
        printf("3. Update DATABASE\n");
        printf("4. Search\n");
        printf("5. Save DATABASE\n");
        printf("6. EXIT\n");
        printf("Enter the choice: ");

        scanf("%d", &choice);
        if(choice != 6)
        {
            if(flag == 0 && choice != 3)
            {
                printf("INFO : First perform update operation\n");
                continue;
            }

            if(flag == 1 && choice == 3)
            {
                printf("INFO : Update operation is possible only once\n");
                continue;
            }
        }
        switch (choice)
        {
            case 1:
            // calling the argument_list to create linked list as well compare with database list
                arguments_list(argc,argv,&head1,head2);
            // calling create_database to push the data into hash table
                create_database(head1, h_t);
                break;
            case 2:
            // calling dispplay_content to dispaly the content which is prasent in the hash table
                if(display_content(h_t)==SUCCESS)
                    printf("\nINFO : Successfully Displayed\n");
                break;
            case 3:
            flag=1;
            // calling data_base_file_check to check the user input contain database file or not
                if(data_base_file_check(argc, argv, &head2) == FAILURE)
                {
                    printf("INFO : Database file loading failed\n");
                    break;
                }
            // calling update_list to push the content into the hash table 
                if(update_list(h_t, &head2) == SUCCESS)
                {
                    flag = 1;
                    printf("\nINFO : Update operation successfully completed\n");
                }
                else
                {
                    printf("\nINFO : Update operation failed\n");
                }
                break;
            case 4:
            // calling search to search the the word in the hash table
                if(search(h_t)==SUCCESS)
                    printf("\nINFO : Successfully Searched\n");
                break;
            case 5:
            // saving the all files data in a single database 
                if(save(h_t)==SUCCESS)
                    printf("\nINFO : Successfully Saved \n");
                break;
            case 6:
                printf("\nINFO : Exiting...\n");
                break;

            default:
                printf("\nINFO : Invalid choice\n\n");
                break;
        }
    } while (choice != 6);

    return 0;
}