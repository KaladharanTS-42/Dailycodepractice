
#include<stdio.h>
#include<string.h>
#define size 10

char word[size][30];
int occupied[size];

int hashFunction(char str[])
{
    int sum=0,i;

    for(i=0;str[i]!='\0';i++)
        sum=sum+str[i];

    return sum%size;
}

void addWord()
{
    char str[30];
    int index,i;

    printf("Enter word: ");
    scanf("%29s",str);

    index=hashFunction(str);

    for(i=0;i<size;i++)
    {
        if(occupied[index]==0)
        {
            strcpy(word[index],str);
            occupied[index]=1;
            printf("Word added successfully\n");
            return;
        }

        index=(index+1)%size;
    }

    printf("Dictionary is full\n");
}

void searchWord()
{
    char str[30];
    int index,i;

    printf("Enter word to search: ");
    scanf("%29s",str);

    index=hashFunction(str);

    for(i=0;i<size;i++)
    {
        if(occupied[index]==0)
            break;

        if(strcmp(word[index],str)==0)
        {
            printf("Word found at index %d\n",index);
            return;
        }

        index=(index+1)%size;
    }

    printf("Word not found\n");
}

void display()
{
    int i;

    printf("\nDictionary Words:\n");

    for(i=0;i<size;i++)
    {
        if(occupied[i]==1)
            printf("Index %d : %s\n",i,word[i]);
    }
}

void main()
{
    int ch,i;

    for(i=0;i<size;i++)
        occupied[i]=0;

    do
    {
        printf("\n1.Add Word");
        printf("\n2.Search Word");
        printf("\n3.Display Dictionary");
        printf("\n4.Exit");
        printf("\nEnter your choice: ");
        scanf("%d",&ch);

        switch(ch)
        {
            case 1: addWord(); break;
            case 2: searchWord(); break;
            case 3: display(); break;
            case 4: printf("Exit"); break;
            default: printf("Invalid choice");
        }

    }while(ch!=4);
}
