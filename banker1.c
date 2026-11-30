#include<stdio.h>

int n,m;
int Alloc[10][10];
int Max[10][10];
int Need[10][10];
int Avail[10];

void accept_matrix(int A[][10])
{
    int i,j;

    for(i=0;i<n;i++)
    {
        for(j=0;j<m;j++)
        {
            scanf("%d",&A[i][j]);
        }
    }
}

void accept_available()
{
    int i;

    printf("\nEnter Available resources:\n");

    for(i=0;i<m;i++)
    {
        scanf("%d",&Avail[i]);
    }
}

void find_need()
{
    int i,j;

    for(i=0;i<n;i++)
    {
        for(j=0;j<m;j++)
        {
            Need[i][j]=Max[i][j]-Alloc[i][j];
        }
    }
}

void display_matrix()
{
    int i,j;

    printf("\nProcess\tAllocation\tMax\tNeed");
    printf("\n\tA B C\tA B C\tA B C");

    for(i=0;i<n;i++)
    {
        printf("\nP%d\t",i);

        for(j=0;j<m;j++)
            printf("%3d",Alloc[i][j]);

        printf("\t");

        for(j=0;j<m;j++)
            printf("%3d",Max[i][j]);

        printf("\t");

        for(j=0;j<m;j++)
            printf("%3d",Need[i][j]);
    }

    printf("\n");
}

void display_available()
{
    int i;

    printf("\nAvailable:\t");

    for(i=0;i<m;i++)
    {
        printf("%d\t",Avail[i]);
    }

    printf("\n");
}

int main()
{
    int option;

    printf("Enter no. of processes and no. of resources: ");
    scanf("%d%d",&n,&m);

    option=0;

    while(option!=7)
    {
        printf("\n\n========== BANKER'S ALGORITHM ==========");

        printf("\n1. Accept Allocation");
        printf("\n2. Accept Max");
        printf("\n3. Calculate Need");
        printf("\n4. Accept Available");
        printf("\n5. Display Allocation, Max and Need");
        printf("\n6. Display Available");
        printf("\n7. Exit");

        printf("\nEnter your option: ");
        scanf("%d",&option);

        switch(option)
        {
            case 1:
                printf("\nEnter Allocation Matrix:\n");
                accept_matrix(Alloc);
                break;

            case 2:
                printf("\nEnter Max Matrix:\n");
                accept_matrix(Max);
                break;

            case 3:
                find_need();
                printf("\nNeed matrix calculated.\n");
                break;

            case 4:
                accept_available();
                break;

            case 5:
                display_matrix();
                break;

            case 6:
                display_available();
                break;

            case 7:
                printf("\nProgram terminated.\n");
                break;

            default:
                printf("\nInvalid option.\n");
        }
    }

    return 0;
}