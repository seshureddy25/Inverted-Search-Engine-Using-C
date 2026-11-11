#include "common.h"

int update_list(hash *h_t, file_list2 **head2)
{
    file_list2 *temp_head2 = *head2;
    if (temp_head2 == NULL)
    {
        printf("INFO : No files available for updating\n");
        return FAILURE;
    }
    while (temp_head2 != NULL)
    { 
        // opening file to read content
        FILE *ptr = fopen(temp_head2->file_name, "r");
        if (ptr == NULL)
        {
            printf("INFO : Unable to open %s\n",temp_head2->file_name);
            temp_head2 = temp_head2->link;
            continue;
        }
        char str[100];
        // "%99s " is used to read upto space 
        while (fscanf(ptr, "%99s", str) == 1)
        {
            // calling get_hash_index ton find the index
            int index = get_hash_index(str);

            mainnode *main_temp = h_t[index].h_link;
            while (main_temp != NULL)
            {
                // comparing with words
                if (strcmp(main_temp->word, str) == 0)
                {
                    break;
                }
                main_temp = main_temp->main_link;
            }
            // if data not matches with existing data 
            if (main_temp != NULL)
            {
                // comparing the file names 
                subnode *sub_temp = main_temp->main_sub_link;
                while (sub_temp != NULL)
                {
                    if (strcmp(sub_temp->file_name,temp_head2->file_name) == 0)
                    {
                        break;
                    }
                    sub_temp = sub_temp->sub_link;
                }
                // if it matches the file name in the hash table
                if (sub_temp != NULL)
                {
                    // increase the word count
                    sub_temp->word_count++;
                }
                else
                {
                    // creating newnode 
                    subnode *new_subnode =calloc(1, sizeof(subnode));
                    if (new_subnode == NULL)
                    {
                        fclose(ptr);
                        printf("INFO : Memory allocation failed\n");
                        return FAILURE;
                    }
                    // copying the file name into the subnode of main node
                    snprintf(new_subnode->file_name, sizeof(new_subnode->file_name),"%s", temp_head2->file_name);
                    new_subnode->word_count = 1;
                    new_subnode->sub_link = NULL;
                    if(main_temp->main_sub_link == NULL)
                    {
                        main_temp->main_sub_link = new_subnode;
                    }
                    else
                    {
                        subnode *sub_temp = main_temp->main_sub_link;
                        // checking 
                        while(sub_temp->sub_link != NULL)
                            sub_temp = sub_temp->sub_link;

                        sub_temp->sub_link = new_subnode;
                    }
                    main_temp->file_count++;
                }
            }
            else
            {
                mainnode *new_mainnode =calloc(1, sizeof(mainnode));
                if (new_mainnode == NULL)
                {
                    fclose(ptr);
                    printf("INFO : Memory allocation failed\n");
                    return FAILURE;
                }
                strcpy(new_mainnode->word, str);
                new_mainnode->file_count = 1;
                subnode *new_subnode =calloc(1, sizeof(subnode));
                if (new_subnode == NULL)
                {
                    free(new_mainnode);
                    fclose(ptr);
                    printf("INFO : Memory allocation failed\n");
                    return FAILURE;
                }
                snprintf(new_subnode->file_name,sizeof(new_subnode->file_name), "%s",temp_head2->file_name );
                new_subnode->word_count = 1;
                new_mainnode->main_sub_link = new_subnode;
                if (h_t[index].h_link == NULL)
                {
                    h_t[index].h_link = new_mainnode;
                }
                else
                {
                    mainnode *main_tail = h_t[index].h_link;

                    while (main_tail->main_link != NULL)
                        main_tail = main_tail->main_link;

                    main_tail->main_link = new_mainnode;
                }
            }
        }
        fclose(ptr);
        temp_head2 = temp_head2->link;
    }
    return SUCCESS;
}
