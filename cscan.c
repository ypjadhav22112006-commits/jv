#include<stdio.h>
#include<stdlib.h>

int main()
{
    int queue[20], queue1[20], queue2[20];
    int n, head, i, j, k, seek=0, max;
    int diff, temp, temp1=0, temp2=0;
    float avg;

    printf("Enter the number of requests: ");
    scanf("%d",&n);

    printf("Enter the head position: ");
    scanf("%d",&head);

    printf("Enter the maximum cylinder: ");
    scanf("%d",&max);

    printf("Enter the requests: ");

    for(i=0;i<n;i++)
    {
        scanf("%d",&temp);

        if(temp>=head)
        {
            queue1[temp1]=temp;
            temp1++;
        }
        else
        {
            queue2[temp2]=temp;
            temp2++;
        }
    }

    for(i=0;i<temp1;i++)
    {
        for(j=i+1;j<temp1;j++)
        {
            if(queue1[i]>queue1[j])
            {
                temp=queue1[i];
                queue1[i]=queue1[j];
                queue1[j]=temp;
            }
        }
    }

    for(i=0;i<temp2;i++)
    {
        for(j=i+1;j<temp2;j++)
        {
            if(queue2[i]>queue2[j])
            {
                temp=queue2[i];
                queue2[i]=queue2[j];
                queue2[j]=temp;
            }
        }
    }

    for(i=1,j=0;j<temp1;i++,j++)
        queue[i]=queue1[j];

    queue[i]=max;
    queue[i+1]=0;

    for(i=temp1+3,j=0;j<temp2;i++,j++)
        queue[i]=queue2[j];

    queue[0]=head;

    for(j=0;j<temp1;j++)
        printf("%d  ",queue1[j]);

    printf("\n\n");

    for(j=0;j<temp2;j++)
        printf("%d  ",queue2[j]);

    printf("\n\n");

    for(j=0;j<=n+2;j++)
        printf("%d  ",queue[j]);

    printf("\n\n");

    for(j=0;j<=n+1;j++)
    {
        diff=abs(queue[j+1]-queue[j]);
        seek+=diff;

        printf("\nDisk head moves from %d to %d with seek %d\n",
        queue[j],queue[j+1],diff);
    }

    printf("\nTotal seek time is %d\n",seek);

    avg=seek/(float)n;

    printf("\nAverage seek time is %f\n",avg);

    return 0;
}