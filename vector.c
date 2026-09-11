#include <stdio.h>

#define MAX 10
#define INF 999

int main()
{
    int n;
    int cost[MAX][MAX];
    int distance[MAX][MAX];
    int nextHop[MAX][MAX];
    int i, j, k;
    int changed;

    printf("Enter number of nodes:");
    scanf("%d", &n);

    printf("In Enter the cost matrix:\n");
    printf("Enter %d for no direct communication:\n", INF);

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            scanf("%d", &cost[i][j]);

            if(i == j)
                cost[i][j] = 0;
        }
    }

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            distance[i][j] = cost[i][j];

            if(i == j)
                nextHop[i][j] = j;
            else if(cost[i][j] != INF)
                nextHop[i][j] = j;
            else
                nextHop[i][j] = -1;
        }
    }

    do
    {
        changed = 0;

        for(i = 0; i < n; i++)
        {
            for(j = 0; j < n; j++)
            {
                for(k = 0; k < n; k++)
                {
                    if(cost[i][k] != INF &&
                       distance[k][j] != INF)
                    {
                        if(distance[i][j] >
                           cost[i][k] + distance[k][j])
                        {
                            distance[i][j] =
                                cost[i][k] + distance[k][j];

                            nextHop[i][j] = nextHop[i][k];

                            changed = 1;
                        }
                    }
                }
            }
        }

    } while(changed);

    printf("\nFinal Routing Table:\n");
    printf("Source\tDestination\tCost\tNext Hop\n");
    printf("------------------------------------------\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            printf("N%d\tN%d\t\t", i + 1, j + 1);

            if(distance[i][j] == INF)
                printf("INF\t");
            else
                printf("%d\t", distance[i][j]);

            if(nextHop[i][j] == -1)
                printf("-\n");
            else
                printf("N%d\n", nextHop[i][j] + 1);
        }
    }

    return 0;
}