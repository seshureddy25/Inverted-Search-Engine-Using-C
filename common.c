#include "common.h"
// finding the hash index
int get_hash_index(const char *word)
{
    if (word == NULL || word[0] == '\0')
    {
        return 26;
    }
    unsigned char ch = (unsigned char)word[0];
    if (isalpha(ch))
    {
        return (tolower(ch) - 'a');
    }
    return 26;
}
int file_validation_check(const char *filename)
{
    // checking the ".txt" extansion 
    if(filename == NULL)
        return FAILURE;
    const char *ext = strrchr(filename, '.');
    if (ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf("INFO : %s Invalid file name\n", filename);
        return FAILURE;
    }
    // trying to open file
    FILE *ptr = fopen(filename, "r");
    if (ptr == NULL)
    {
        printf("INFO : Cannot open file %s\n", filename);
        return FAILURE;
    }
    char str[400];
    // checking the file containing any data prasence
    if (fgets(str, sizeof(str), ptr) == NULL)
    {
        fclose(ptr);
        return SUCCESS;
    }
    // Remove newline characters from the end
    str[strcspn(str, "\r\n")] = '\0';
    int len = strlen(str);
    if (len >= 2 && str[0] == '#' && str[len - 1] == '#')
    {
        fclose(ptr);
        return FOUND;
    }

    fclose(ptr);
    return SUCCESS;
}
int file_validation_check1(const char *filename)
{
    // checking the ".txt" extansion 
    if(filename == NULL)
        return FAILURE;
    const char *ext = strrchr(filename, '.');
    if (ext == NULL || strcmp(ext, ".txt") != 0)
    {
        //printf("INFO : %s Invalid file name\n", filename);
        return FAILURE;
    }
    // trying to open file
    FILE *ptr = fopen(filename, "r");
    if (ptr == NULL)
    {
       // printf("INFO : Cannot open file %s\n", filename);
        return FAILURE;
    }
    char str[400];
    // checking the file containing any data prasence
    if (fgets(str, sizeof(str), ptr) == NULL)
    {
        fclose(ptr);
        return SUCCESS;
    }
    // Remove newline characters from the end
    str[strcspn(str, "\r\n")] = '\0';
    int len = strlen(str);
    if (len >= 2 && str[0] == '#' && str[len - 1] == '#')
    {
        fclose(ptr);
        return FOUND;
    }

    fclose(ptr);
    return SUCCESS;
}

int data_base_file_check(int argc, char *str[], file_list2 **head2)
{
    for(int i = 1; i < argc; i++)
    {
        // check the any file contains starting with "#" and line ending with "#"
        if(file_validation_check1(str[i]) == FOUND)
        {
            if(create_database_file_list(str[i], head2) == FAILURE)
                return FAILURE;
        }
    }
    return SUCCESS;
}
int add_database_file(file_list2 **head2, const char *filename)
{
    file_list2 *temp = *head2;
    while(temp != NULL)
    {
        if(strcmp(temp->file_name, filename) == 0)
            return SUCCESS;

        temp = temp->link;
    }
    // ".txt" extension check
    const char *ext = strrchr(filename, '.');
    if(ext == NULL || strcmp(ext, ".txt") != 0)
        return FAILURE;

    if(filename == NULL || strlen(filename) >= FILE_SIZE)
    {
        printf("INFO : File name is too long\n");
        return FAILURE;
    }
    file_list2 *newnode = malloc(sizeof(file_list2));
    if(newnode == NULL)
        return FAILURE;

    snprintf(newnode->file_name,sizeof(newnode->file_name), "%s", filename);
    newnode->link = NULL;
    if(*head2 == NULL)
    {
        *head2 = newnode;
    }
    else
    {
        temp= *head2;
        while(temp->link != NULL)
            temp = temp->link;

        temp->link = newnode;
    }
    return SUCCESS;
}
int create_database_file_list(const char *filename,file_list2 **head2)
{
    // open the file 
    FILE *ptr = fopen(filename, "r");
    if(ptr == NULL)
    {
        //printf("INFO: Unable to open %s\n", filename);
        return FAILURE;
    }

    char line[1000];
    // reading the data until new line
    while(fgets(line, sizeof(line), ptr) != NULL)
    {
        char *token = strtok(line, ";");
        // Skip index, word and file_count
        for(int i = 0; i < 3 && token != NULL; i++)
            token = strtok(NULL, ";");

        // Read word_count and file_name pairs
        while(token != NULL)
        {
            // token contains word_count
            token = strtok(NULL, ";");
            if(token == NULL || token[0] == '#')
                break;
            // token contains file_name
            //strcspn = Number of characters before the first matching character.
            token[strcspn(token, "\r\n")] = '\0';
            if(add_database_file(head2, token) == FAILURE)
            {
                fclose(ptr);
                return FAILURE;
            }
            // continueing after ; data
            token = strtok(NULL, ";");
        }
    }
    fclose(ptr);
    return SUCCESS;
}
void arguments_list(int argc, char *argv[],file_list1 **head1, file_list2 *head2)
{
    for(int i = 1; i < argc; i++)
    {
        // calling the create_list to create a single list
        if(file_validation_check(argv[i]) == SUCCESS)
        {
            create_list(head1, head2, argv[i]);
        }
    }
}
void create_list(file_list1 **head1,file_list2 *head2, const char *filename)
{
   //Create a temporary variable to avoid losing the link.
    file_list2 *temp_head2 = head2;
    // travesing the batabase list to compare 
    while(temp_head2 != NULL)
    {
        if(strcmp(temp_head2->file_name, filename) == 0)
        {
            printf("INFO: %s already exists in database\n", filename);
            return;
        }
        temp_head2 = temp_head2->link;
    }
    // comapring with already inserted filename to avoid the duplicate
    file_list1 *temp = *head1;
    while (temp != NULL)
    {
        if (strcmp(temp->file_name, filename) == 0)
        {
            printf("INFO : %s Already exists\n", filename);
            return;
        }
        temp = temp->link;
    }
    if(filename == NULL || strlen(filename) >= FILE_SIZE)
    {
        printf("INFO : File name is too long\n");
        return;
    }
    // creating the newnode to store the data
    file_list1 *newnode = malloc(sizeof(file_list1));
    if (newnode == NULL)
    {
        printf("INFO : Memory allocation failed\n");
        return ;
    }
    snprintf(newnode->file_name, sizeof(newnode->file_name), "%s", filename);
    newnode->link = NULL;
    // checking the head is null or not if not traverse the list then insert at end
    if (*head1 == NULL)
    {
        *head1 = newnode;
    }
    else
    {
        temp = *head1;
        while (temp->link != NULL)
            temp = temp->link;

        temp->link = newnode;
    }
    return ;
}
// checking whether the hash table contains data or not
int check_hash_table(hash *H_T)
{
    for(int i=0;i<27;i++)
    {
        if(H_T[i].h_link!=NULL)
            return SUCCESS;
    }
    return LIST_EMPTY;
}