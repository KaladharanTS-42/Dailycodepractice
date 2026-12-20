
#include<stdio.h>
#define size 20

int heap[size];
int count=0;

void addEmployee()
{
    int salary,i,temp;

    if(count==size)
    {
        printf("Employee list is full\n");
        return;
    }

    printf("Enter employee salary: ");
    scanf("%d",&salary);

    i=count;
    heap[count]=salary;
    count++;

    while(i>0 && heap[(i-1)/2]<heap[i])
    {
        temp=heap[i];
        heap[i]=heap[(i-1)/2];
        heap[(i-1)/2]=temp;

        i=(i-1)/2;
    }

    printf("Employee added successfully\n");
}

void display()
{
    int i;

    if(count==0)
    {
        printf("No employee records\n");
        return;
    }

    printf("Employee Salary Rankings:\n");

    for(i=0;i<count;i++)
        printf("%d\n",heap[i]);
}

void topEmployee()
{
    if(count==0)
    {
        printf("No employee records\n");
        return;
    }

    printf("Top Employee Salary: %d\n",heap[0]);
}

void main()
{
    int ch;

    do
    {
        printf("\n1.Add Employee");
        printf("\n2.Display Rankings");
        printf("\n3.Display Top Employee");
        printf("\n4.Exit");
        printf("\nEnter your choice: ");
        scanf("%d",&ch);

        switch(ch)
        {
            case 1: addEmployee(); break;
            case 2: display(); break;
            case 3: topEmployee(); break;
            case 4: printf("Exit"); break;
            default: printf("Invalid choice");
        }

    }while(ch!=4);
}
