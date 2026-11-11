#include "common.h"

void create_database(file_list1 *head1, hash h_t[])
{
    if(head1==NULL)
    {
        printf("INFO : File not found\n");
        return;
    }
    file_list1 *temp_head = head1;
    while (temp_head != NULL)
    {
        FILE *ptr = fopen(temp_head->file_name, "r");
        if (ptr == NULL)
        {
            printf("INFO : Unable to open file %s\n",temp_head->file_name);
            temp_head = temp_head->link;
            continue;
        }
        char str[WORD_SIZE];
        while (fscanf(ptr, "%99s", str) == 1)
        {
            int index = get_hash_index(str);
            // Search for the word in the hash table
            mainnode *main_temp = h_t[index].h_link;
            while (main_temp != NULL)
            {
                if (strcmp(main_temp->word, str) == 0)
                    break;

                main_temp = main_temp->main_link;
            }
            // Word already exists
            if (main_temp != NULL)
            {
                subnode *sub_temp = main_temp->main_sub_link;
                // Check whether the file already exists
                while (sub_temp != NULL)
                {
                    if (strcmp(sub_temp->file_name, temp_head->file_name) == 0)
                    {
                        sub_temp->word_count++;
                        break;
                    }
                    sub_temp = sub_temp->sub_link;
                }
                // Word exists, but file does not exist
                if (sub_temp == NULL)
                {
                    subnode *new_subnode =calloc(1, sizeof(subnode));

                    if (new_subnode == NULL)
                    {
                        printf("INFO : Memory allocation failed\n");
                        fclose(ptr);
                        return;
                    }

                    new_subnode->word_count = 1;
                    snprintf(new_subnode->file_name, sizeof(new_subnode->file_name),"%s", temp_head->file_name);
                    new_subnode->sub_link = NULL;
                    // Insert at the end of subnode list
                    if (main_temp->main_sub_link == NULL)
                    {
                        main_temp->main_sub_link = new_subnode;
                    }
                    else
                    {
                        subnode *last = main_temp->main_sub_link;
                        while (last->sub_link != NULL)
                            last = last->sub_link;
                        last->sub_link = new_subnode;
                    }
                    main_temp->file_count++;
                }
            }
            // Word does not exist
            else
            {
                mainnode *new_mainnode =calloc(1, sizeof(mainnode));
                if (new_mainnode == NULL)
                {
                    printf("INFO : Memory allocation failed\n");
                    fclose(ptr);
                    return;
                }
                subnode *new_subnode =calloc(1, sizeof(subnode));

                if (new_subnode == NULL)
                {
                    printf("INFO : Memory allocation failed\n");
                    free(new_mainnode);
                    fclose(ptr);
                    return;
                }
                // Assign word to main node
                snprintf(new_mainnode->word, sizeof(new_mainnode->word), "%s", str);
                // Assign filename to subnode
                snprintf(new_subnode->file_name,sizeof(new_subnode->file_name), "%s", temp_head->file_name);
                new_mainnode->file_count = 1;
                new_subnode->word_count = 1;
                new_mainnode->main_sub_link = new_subnode;
                // Insert mainnode into hash table
                if (h_t[index].h_link == NULL)
                {
                    h_t[index].h_link = new_mainnode;
                }
                else
                {
                    mainnode *last = h_t[index].h_link;
                    while (last->main_link != NULL)
                        last = last->main_link;

                    last->main_link = new_mainnode;
                }
            }
        }
        fclose(ptr);
        temp_head = temp_head->link;
    }
    printf("\nINFO : Successfully created DATABASE\n");
}