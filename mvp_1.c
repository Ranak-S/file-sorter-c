#include<stdio.h>
#include<string.h>
#include<errno.h>
#include<dirent.h>
#include<direct.h>
#include<unistd.h>





struct filedata{
    char fn[50];
    char lbl[20];
};

void split(char word[],struct filedata *entry );
void move( struct filedata files[], char str[], int count);
void undo();
int sort();
int menu();

int const MAX_FILES = 200;

void split(char word[],struct filedata *entry )
{
    int i=0,j=0;
    char fn[50],label[20]; 
    
    while (((word[i]<=57)&&(word[i]>=48))||(word[i]==')'))
    {
        i++;
    }

    while (word[i]==' ')
    {
        i++;
    }
    
    while ((word [i]!='\t')&&(word[i]!='$'))
    {
        fn[j++]=word[i++];
    }
    int l = strlen(word);
    fn[j]='\0';
    
    while ((word [i]=='\t')||(word[i]==' ')||(word[i]=='$'))
    i++;
    
    int k=0;
    for (k=0; i<l;k++,i++)
    {
        label[k]=word[i];
    }
    label[k]='\0';

    strcpy(entry->fn, fn);
    strcpy(entry->lbl, label);

    entry->fn[strcspn(entry->fn, "\r\n")] = '\0';
    entry->lbl[strcspn(entry->lbl, "\r\n")] = '\0';

}


void move( struct filedata files[], char str[], int count)
{
    int fs=0,ff=0;
    FILE *log;
    log = fopen("log.txt","w");

    for (int i=0; i<count; i++)
    {
        if (files[i].fn[0] == '\0' || files[i].lbl[0] == '\0')
        continue;

        

        char src[512];
        char label_dir[512];
        char dst[512];

        for (int j = 0; files[i].fn[j]; j++) 
        {
            if ((unsigned char)files[i].fn[j] == 0xA0)
                files[i].fn[j] = ' ';
        }


        sprintf(src, "%s\\%s", str, files[i].fn);
        sprintf(label_dir, "%s\\%s", str, files[i].lbl);
        sprintf(dst, "%s\\%s\\%s", str, files[i].lbl, files[i].fn);

    
        _mkdir(label_dir);


        
        if (rename(src, dst) == 0) {
            fs++;
           fprintf(log, "OK|%s|%s\n",src,dst);
        } else {
            perror("Error moving file ");
            printf("File : %s\n",files[i].fn);
            ff++;
            fprintf(log, "FAIL|%s|%s\n", src, strerror(errno));

        }

    }
    for (int j=0;j<=40;j++){
        printf("---");
    }
    printf("\nExecution complete: %d files moved out of %d.\n\t\t%d files failed",fs,count,ff);
    fclose(log);
    
}

void undo()
{
    FILE *log = fopen("log.txt", "r");
    if (!log) {
        perror("log open failed");
        return;
    }

    char line[1024];
    char status[10], src[512], dst[512];

    while (fgets(line, sizeof(line), log)) {
        if (sscanf(line, "%9[^|]|%511[^|]|%511[^\n]", status, src, dst) == 3) {
            if (strcmp(status, "OK") == 0) {
                rename(dst, src);
            }
        }
    }

    printf("Finished moving the files to the previous location\n");

    fclose(log);  
}


int sort()
{
     
    char str[120];
    
    printf("Enter the file path that you want to be listed\n");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';


    FILE * fp;
    fp = fopen("labels.txt","r");
    if (fp == NULL)
    {
    printf("Error opening labels...");
    return 1;
    }

    struct filedata files[MAX_FILES];
    int count = 0;

    char line[1024];
        while (fgets(line, sizeof(line), fp) !=NULL)
    {
    split(line, &files[count]);
    count++;

     if (count >= MAX_FILES) 
    {
        printf("Exceeded max file limit\n");
        return 1;
    }

    }

    move(files, str, count);

    
    
}

int menu()
{
    int m;
    while(1){
            
        printf("\nMenu:\n 1)Sort files\n 2)Undo\n 3)Exit\n\nEnter the number of the function you want to enter\n");
        scanf("%d",&m);
        getchar();
        if(m==1) sort();
        else if (m==2) undo();
        else if(m==3) 
        {
            printf("Closing application...");
            return 0;
        }
        else
        {
            printf("Invlaid input\n\n");
        }
}
}




int main(){
    menu();
}




