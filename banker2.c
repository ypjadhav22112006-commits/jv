#include<stdio.h>
#include<stdlib.h>

int n,m;
int alloc[10][10],max[10][10],need[10][10];
int available[10],total[10],work[10],finish[10],seq[10];

void accept()
{
    int i,j;

    printf("Enter no of process:");
    scanf("%d",&n);

    printf("Enter the no of resource type:");
    scanf("%d",&m);

    printf("Enter total instances of each resource type\n");

    for(j=0;j<m;j++)
    {
        printf("%c:",65+j);
        scanf("%d",&total[j]);
    }

    printf("Enter the allocation\n");

    for(i=0;i<n;i++)
    {
        printf("p%d:\n",i);

        for(j=0;j<m;j++)
        {
            printf("%c:",65+j);
            scanf("%d",&alloc[i][j]);
        }
    }

    printf("Enter max need:\n");

    for(i=0;i<n;i++)
    {
        printf("p%d:\n",i);

        for(j=0;j<m;j++)
        {
            printf("%c:",65+j);
            scanf("%d",&max[i][j]);
        }
    }
}

void calc_avail()
{
    int i,j,s;

    for(j=0;j<m;j++)
    {
        s=0;

        for(i=0;i<n;i++)
            s += alloc[i][j];

        available[j]=total[j]-s;
    }
}

void calc_need()
{
    int i,j;

    for(i=0;i<n;i++)
        for(j=0;j<m;j++)
            need[i][j]=max[i][j]-alloc[i][j];
}

void print()
{
    int i,j;

    printf("\n\tAllocation\t\tMax\t\tNeed\n\t");

    for(i=0;i<m;i++)
    {
        for(j=0;j<m;j++)
            printf("%3c",65+j);

        printf("\t");
    }

    for(i=0;i<n;i++)
    {
        printf("\np%d\t",i);

        for(j=0;j<m;j++)
            printf("%3d",alloc[i][j]);

        printf("\t");

        for(j=0;j<m;j++)
            printf("%3d",max[i][j]);

        printf("\t");

        for(j=0;j<m;j++)
            printf("%3d",need[i][j]);

        printf("\t");
    }

    printf("\nAvailable\n");

    for(j=0;j<m;j++)
    {
        printf("%3c",65+j);
        printf("\t");
    }

    printf("\n");

    for(j=0;j<m;j++)
    {
        printf("%3d",available[j]);
        printf("\t");
    }
}

int find()
{
    int i,j;

    for(i=0;i<n;i++)
    {
        if(!finish[i])
        {
            for(j=0;j<m;j++)
                if(need[i][j]>work[j])
                    break;

            if(j==m)
                return i;
        }
    }

    return -1;
}

void bankers()
{
    int i,j,k=0;

    for(i=0;i<n;i++)
        finish[i]=0;

    for(j=0;j<m;j++)
        work[j]=available[j];

    while((i=find())!=-1)
    {
        printf("\nNeed%d(",i);

        for(j=0;j<m;j++)
            printf("%d,",need[i][j]);

        printf("\b)<=work(");

        for(j=0;j<m;j++)
            printf("%d,",work[j]);

        printf("\b)");

        finish[i]=1;

        for(j=0;j<m;j++)
            work[j] +=alloc[i][j];

        printf("\nwork(");

        for(j=0;j<m;j++)
            printf("%d,",work[j]);

        printf("\b)\nFinish(");

        for(j=0;j<n;j++)
            printf("%d,",finish[j]);

        printf("\b)");

        seq[k++]=i;
    }

    if(k==n)
    {
        printf("\n System is in safe state:\nsafe sequence:");

        for(j=0;j<n;j++)
            printf("p%d-",seq[j]);
    }
    else
    {
        printf("\n System is in unsafe state");
    }
}

int main()
{
    int i,j;

    system("clear");

    accept();
    calc_avail();
    calc_need();
    print();
    bankers();

    return 0;
}