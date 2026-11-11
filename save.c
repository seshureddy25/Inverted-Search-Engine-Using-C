#include"common.h"

int save(hash *H_T)
{
    if(check_hash_table(H_T)==LIST_EMPTY)
    {
        printf("INFO : DATABASE is empty\n");
        return FAILURE;
    }
    char str[100];
    printf("Enter file name to store the data : ");
    scanf("%s",str);
    
    char *ext = strrchr(str, '.');
    if (ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf("INFO : Entered file doesn't contain .txt file extension\n");
        return FAILURE;
    }
    FILE *ptr=NULL;
    if((ptr=fopen(str,"w"))==NULL)
    {
        printf("INFO : File is not found\n");
        return FAILURE;
    }
    for(int i=0;i<27;i++)
    {
        if(H_T[i].h_link==NULL)
            continue;

        mainnode *main_temp=H_T[i].h_link;
        while(main_temp!=NULL)
        {
            fprintf(ptr,"#%d;%s;%d;",i,main_temp->word,main_temp->file_count);
            subnode *sub_temp=main_temp->main_sub_link;
            while(sub_temp!=NULL)
            {
                fprintf(ptr,"%d;%s;",sub_temp->word_count,sub_temp->file_name);
                sub_temp=sub_temp->sub_link;
            }
            fprintf(ptr,"#\n");
            main_temp=main_temp->main_link;
        }
    }
    fclose(ptr);
    return SUCCESS;
}