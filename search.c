#include"common.h"

int  search(hash *H_T)
{
    if(check_hash_table(H_T)==LIST_EMPTY)
    {
        printf("INFO : DATABASE is empty\n");
        return FAILURE;
    }
    printf("\n");
    char str[100];
    printf("Enter the word to search : ");
    scanf("%s",str);
    int index = get_hash_index(str);
    if(H_T[index].h_link==NULL)
    {
        printf("INFO : Entered word is not found\n");
        return FAILURE;
    }
    mainnode *main_temp=H_T[index].h_link;
    while(main_temp!=NULL)
    {
        if(strcmp(main_temp->word,str)==0)
        {
            printf("WORD        : %s\n",main_temp->word);
            printf("FILE COUNT  : %d\n",main_temp->file_count);
            subnode *sub_temp=main_temp->main_sub_link;
            while(sub_temp!=NULL)
            {
                printf("WORD COUNT  : %d\n",sub_temp->word_count);
                printf("FILE NAME   : %s\n",sub_temp->file_name);
                sub_temp=sub_temp->sub_link;
            }
            return SUCCESS;
        }
        main_temp=main_temp->main_link;
    }
    printf("INFO : Entered Word not present in the DATABASE\n");
    return FAILURE;
}