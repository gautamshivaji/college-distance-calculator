#include <stdio.h>

#define N 10
#define INF 999999

int main()
{
    int distance[N][N] = {
        {0,100,0,0,0,0,0,200,0,150},
        {100,0,120,0,150,0,0,0,0,0},
        {0,120,0,80,0,0,100,0,0,0},
        {0,0,80,0,100,0,0,0,0,0},
        {0,150,0,100,0,0,0,100,0,0},
        {0,0,0,0,0,0,90,0,100,0},
        {0,0,100,0,0,90,0,0,0,0},
        {200,0,0,0,100,0,0,0,120,0},
        {0,0,0,0,0,100,0,120,0,0},
        {150,0,0,0,0,0,0,0,0,0}
    };

    char places[N][30] = {
        "Main Gate",
        "Admin Block",
        "Computer Science",
        "AIML Department",
        "Library",
        "Mechanical Block",
        "Electronics Block",
        "Canteen",
        "Auditorium",
        "Parking Area"
    };

    int dist[N], visited[N], parent[N];
    int source, destination;
    int i, j, u, min;

    printf("\n===== CAMPUS NAVIGATION SYSTEM =====\n");

    printf("\nAvailable Locations:\n");

    for(i = 0; i < N; i++)
        printf("%d. %s\n", i, places[i]);

    printf("\nEnter Starting Location ID: ");
    scanf("%d", &source);

    printf("Enter Destination Location ID: ");
    scanf("%d", &destination);

    if(source < 0 || source >= N ||
       destination < 0 || destination >= N)
    {
        printf("\nInvalid Location ID!\n");
        return 0;
    }

    // Initialize arrays

    for(i = 0; i < N; i++)
    {
        dist[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }

    dist[source] = 0;

    // Dijkstra's Algorithm

    for(i = 0; i < N - 1; i++)
    {
        min = INF;
        u = -1;

        for(j = 0; j < N; j++)
        {
            if(!visited[j] && dist[j] < min)
            {
                min = dist[j];
                u = j;
            }
        }

        if(u == -1)
            break;

        visited[u] = 1;

        for(j = 0; j < N; j++)
        {
            if(distance[u][j] > 0 && !visited[j])
            {
                if(dist[u] + distance[u][j] < dist[j])
                {
                    dist[j] = dist[u] + distance[u][j];
                    parent[j] = u;
                }
            }
        }
    }

    // Display result

    if(dist[destination] == INF)
    {
        printf("\nNo route available!\n");
    }
    else
    {
        int path[N], count = 0;
        int current = destination;

        while(current != -1)
        {
            path[count++] = current;
            current = parent[current];
        }

        printf("\n===== ROUTE DETAILS =====\n");

        printf("\nStarting Point: %s", places[source]);
        printf("\nDestination: %s", places[destination]);

        printf("\n\nShortest Route:\n");

        for(i = count - 1; i >= 0; i--)
        {
            printf("%s", places[path[i]]);

            if(i != 0)
                printf(" -> ");
        }

        printf("\n\nTotal Distance: %d metres\n",
               dist[destination]);
    }

    return 0;
}