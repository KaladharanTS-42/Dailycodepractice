
#include<stdio.h>
#define size 5

int queue[size];
int front=-1,rear=-1;

void bookTicket()
{
    int id;

    if((rear+1)%size==front)
    {
        printf("Waiting list is full\n");
        return;
    }

    printf("Enter passenger ID: ");
    scanf("%d",&id);

    if(front==-1)
        front=0;

    rear=(rear+1)%size;
    queue[rear]=id;

    printf("Ticket booked successfully\n");
}

void cancelTicket()
{
    if(front==-1)
    {
        printf("No tickets available\n");
        return;
    }

    printf("Ticket cancelled for ID: %d\n",queue[front]);

    if(front==rear)
    {
        front=-1;
        rear=-1;
    }
    else
        front=(front+1)%size;
}

void display()
{
    int i;

    if(front==-1)
    {
        printf("No passengers in waiting list\n");
        return;
    }

    printf("Passenger Waiting List:\n");

    i=front;

    while(1)
    {
        printf("%d ",queue[i]);

        if(i==rear)
            break;

        i=(i+1)%size;
    }

    printf("\n");
}

void main()
{
    int ch;

    do
    {
        printf("\n1.Book Ticket");
        printf("\n2.Cancel Ticket");
        printf("\n3.Display Waiting List");
        printf("\n4.Exit");
        printf("\nEnter your choice: ");
        scanf("%d",&ch);

        switch(ch)
        {
            case 1: bookTicket(); break;
            case 2: cancelTicket(); break;
            case 3: display(); break;
            case 4: printf("Exit"); break;
            default: printf("Invalid choice");
        }

    }while(ch!=4);
}
