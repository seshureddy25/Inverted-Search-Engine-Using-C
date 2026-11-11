#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stddef.h>
#include <stdarg.h>

#define FAILURE 0
#define SUCCESS 1
#define LIST_EMPTY 2
#define FOUND 3

#define HASH_SIZE 27
#define WORD_SIZE 100
#define FILE_SIZE 30

typedef struct sub_node
{
    int word_count;
    char file_name[FILE_SIZE];
    struct sub_node *sub_link;
} subnode;

typedef struct main_node
{
    char word[WORD_SIZE];
    int file_count;
    struct sub_node *main_sub_link;
    struct main_node *main_link;
} mainnode;

typedef struct hash_t
{
    int idx;
    mainnode *h_link;
} hash;

typedef struct node
{
    char file_name[FILE_SIZE];
    struct node *link;
} file_list1, file_list2;


int data_base_file_check(int argc, char *str[],file_list2 **head2);
void create_list(file_list1 **head1, file_list2 *head2,const char *filename);
int file_validation_check(const char *filename);
void create_database(file_list1 *head1, hash h_t[]);
int search(hash *H_T);
int display_content(hash *H_T);
int save(hash *H_T);
int check_hash_table(hash *H_T);
void arguments_list(int argc,  char *argv[],file_list1 **head1,file_list2 *head2);
int create_database_file_list(const char *filename,file_list2 **head2);
int update_list(hash *h_t, file_list2 **head2);
int add_database_file(file_list2 **head2, const char *filename);
int get_hash_index(const char *word);

#endif
