#include"common.h"

int  display_content(hash *H_T)
{
    // calling check_hash_table to check the content presence
    if(check_hash_table(H_T)==LIST_EMPTY)
    {
        printf("INFO : DATABASE is empty\n");
        return FAILURE;
    }
    // printing the content in order
    printf("%-10s %-15s %-12s %-12s %-15s\n","INDEX", "WORD", "FILE COUNT", "WORD COUNT", "FILE NAME");
    for(int i=0;i<27;i++)
    {
        if(H_T[i].h_link==NULL)
            continue;
        mainnode *main_temp=H_T[i].h_link;
        while(main_temp!=NULL)
        {
            printf("%-10d %-15s %-12d", i, main_temp->word, main_temp->file_count);
            subnode *sub_temp=main_temp->main_sub_link;
            while(sub_temp!=NULL)
            {
                printf(" %-12d %-15s", sub_temp->word_count, sub_temp->file_name);
                sub_temp=sub_temp->sub_link;
            }
            printf("\n");
            main_temp=main_temp->main_link;
        }
    }
    return SUCCESS;
}