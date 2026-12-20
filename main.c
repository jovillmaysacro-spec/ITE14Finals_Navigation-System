
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <time.h>

#include "graph.c"
#include "heap.c"
#include "avl.c"
#include "stack.c"
#include "fileio.c"
#include "sort.c"

#define WALKING_SPEED_M_PER_MIN 80.0
#define MAX_TOUR_DESTINATIONS 20

#define HISTORY_FILE "search_history.txt"


// ==========================================
// INPUT HELPERS
// ==========================================

void readLine(const char *prompt, char *buffer, int size)
{
    printf("%s", prompt);

    if (fgets(buffer, size, stdin) == NULL)
    {
        buffer[0] = '\0';
        return;
    }

    buffer[strcspn(buffer, "\n")] = '\0';
}

int readNumber(const char *prompt)
{
    char input[50];
    char *end;
    long value;

    while (1)
    {
        readLine(prompt, input, sizeof(input));

        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end))
        {
            end++;
        }

        if (end != input &&
            *end == '\0' &&
            value >= INT_MIN &&
            value <= INT_MAX)
        {
            return (int)value;
        }

        printf("Invalid input. Please enter a number.\n");
    }
}

// ==========================================
// LOCATION CODES
// ==========================================

// Codes are based on the permanent graph index.
// Example: vertex 0 = LOC001.

void generateCode(int index, char *code)
{
    sprintf(code, "LOC%03d", index + 1);
}

int findLocationByCode(Graph *graph, const char *code)
{
    if (graph == NULL || code == NULL)
    {
        return -1;
    }

    if (strlen(code) != 6 ||
        toupper((unsigned char)code[0]) != 'L' ||
        toupper((unsigned char)code[1]) != 'O' ||
        toupper((unsigned char)code[2]) != 'C')
    {
        return -1;
    }

    for (int i = 3; i < 6; i++)
    {
        if (!isdigit((unsigned char)code[i]))
        {
            return -1;
        }
    }

    int number = atoi(code + 3);
    int index = number - 1;

    if (index < 0 || index >= graph->vCount)
    {
        return -1;
    }

    return index;
}

void recordSearch(SearchStack *history, const char *location)
{
    if (!pushSearch(history, location))
    {
        printf("Search history is full.\n");
    }
}


/* Convert seconds into a readable duration. */
void formatDuration(long long totalSeconds, char *buffer, size_t size)
{
    if (totalSeconds < 0)
    {
        snprintf(buffer, size, "Unknown");
    }
    else if (totalSeconds < 60)
    {
        snprintf(buffer, size, "%lld sec", totalSeconds);
    }
    else if (totalSeconds % 60 == 0)
    {
        snprintf(buffer, size, "%lld min", totalSeconds / 60);
    }
    else
    {
        snprintf(buffer, size, "%lld min %lld sec",
                 totalSeconds / 60, totalSeconds % 60);
    }
}

/* Walking-time estimate using the project's configurable assumed speed. */
long long distanceToSeconds(int distance)
{
    if (distance < 0)
        return -1;

    return (long long)((distance * 60.0 / WALKING_SPEED_M_PER_MIN) + 0.999999);
}

/* Find the weight of one edge in the graph's adjacency list. */
int getEdgeDistance(const Graph *graph, int from, int to)
{
    if (graph == NULL || from < 0 || to < 0 ||
        from >= graph->vCount || to >= graph->vCount)
        return -1;

    Edge *edge = graph->vertices[from].head;
    while (edge != NULL)
    {
        if (edge->dest == to)
            return edge->weight;
        edge = edge->next;
    }

    return -1;
}

/* Sum the edge weights along the parent path produced by BFS or Dijkstra. */
int getParentPathDistance(const Graph *graph, int destination)
{
    if (graph == NULL || destination < 0 || destination >= graph->vCount)
        return -1;

    int total = 0;
    int current = destination;
    int steps = 0;

    while (graph->vertices[current].parent != -1)
    {
        int parent = graph->vertices[current].parent;
        int weight = getEdgeDistance(graph, parent, current);

        if (weight < 0)
            return -1;

        total += weight;
        current = parent;

        if (++steps > graph->vCount)
            return -1;
    }

    return total;
}

// ==========================================
// INITIAL CAMPUS LOCATIONS
// ==========================================

int initializeCampus(Graph *graph, AVL *tree)
{
    const char *locations[] =
    {
        "Main Gate",
        "Green Gate",
        "Administration Building",
        "Library",
        "Iwag Hall",
        "Batok Hall",
        "Kinaadman Hall",
        "Hiraya Hall",
        "Hinang Hall",
        "Villares Hall",
        "CAA",
        "Kalinaw",
        "Gymnasium",
        "Cafeteria",
        "Student Center"
    };

    int count = sizeof(locations) / sizeof(locations[0]);

    for (int i = 0; i < count; i++)
    {
        int index = addVertex(graph, locations[i]);

        if (index == -1)
        {
            return 0;
        }

        if (!avlInsert(tree, locations[i], index))
        {
            return 0;
        }
    }

    /* Initial undirected campus paths interpreted from the supplied sketch.
       The numbers refer to LOC001 through LOC015. Distances are in meters. */
    const int campusPaths[][3] =
    {
        {1, 5, 10}, {1, 11, 10}, {5, 4, 30}, {4, 3, 15},
        {4, 6, 15}, {6, 12, 12}, {12, 13, 31}, {13, 14, 28},
        {14, 7, 10}, {3, 2, 7}, {2, 7, 12}, {3, 15, 5},
        {15, 7, 3}, {7, 8, 10}, {8, 9, 5}, {8, 14, 6},
        {9, 14, 8}, {9, 10, 22}, {14, 10, 25}
    };

    int pathCount = (int)(sizeof(campusPaths) / sizeof(campusPaths[0]));
    for (int i = 0; i < pathCount; i++)
    {
        int from = campusPaths[i][0] - 1;
        int to = campusPaths[i][1] - 1;
        int distance = campusPaths[i][2];

        if (!addEdge(graph, from, to, distance))
        {
            printf("Warning: Could not add initial path LOC%03d to LOC%03d.\n",
                   from + 1, to + 1);
        }
    }

    return 1;
}

// ==========================================
// OPTION 1: LIST ALL LOCATIONS
// ==========================================

void listLocations(Graph *graph)
{
    printf("\n========== CAMPUS LOCATIONS ==========\n");

    if (graph->vCount == 0)
    {
        printf("No locations available.\n");
        return;
    }

    for (int i = 0; i < graph->vCount; i++)
    {
        char code[10];
        generateCode(i, code);

        printf("%-8s | %s\n",
               code,
               graph->vertices[i].locationName);
    }

    printf("=====================================\n");
    printf("Total locations: %d\n", graph->vCount);
}

// ==========================================
// OPTION 2: SEARCH BY NAME
// ==========================================

void searchByName(Graph *graph, AVL *tree, SearchStack *history)
{
    char name[MAX_NAME_LEN];

    readLine("\nEnter location name: ", name, sizeof(name));

    int index = avlFind(tree, name);

    if (index == -1)
    {
        printf("Location not found.\n");
        return;
    }

    char code[10];
    generateCode(index, code);

    printf("\nLocation found!\n");
    printf("Code: %s\n", code);
    printf("Name: %s\n", graph->vertices[index].locationName);

    recordSearch(history, graph->vertices[index].locationName);
}

// ==========================================
// OPTION 3: SEARCH BY CODE
// ==========================================

void searchByCode(Graph *graph, SearchStack *history)
{
    char code[30];

    readLine("\nEnter location code (LOC001): ",
             code, sizeof(code));

    int index = findLocationByCode(graph, code);

    if (index == -1)
    {
        printf("Invalid location code or location not found.\n");
        return;
    }

    char correctCode[10];
    generateCode(index, correctCode);

    printf("\nLocation found!\n");
    printf("Code: %s\n", correctCode);
    printf("Name: %s\n", graph->vertices[index].locationName);

    recordSearch(history, graph->vertices[index].locationName);
}

// ==========================================
// ROUTE INPUT HELPER
// ==========================================

int getRouteLocations(Graph *graph, int *source, int *destination)
{
    char code[30];

    readLine("\nEnter starting location code: ",
             code, sizeof(code));

    *source = findLocationByCode(graph, code);

    if (*source == -1)
    {
        printf("Starting location not found.\n");
        return 0;
    }

    readLine("Enter destination location code: ",
             code, sizeof(code));

    *destination = findLocationByCode(graph, code);

    if (*destination == -1)
    {
        printf("Destination not found.\n");
        return 0;
    }

    return 1;
}

// ==========================================
// OPTION 4: FEWEST STOPS (BFS)
// ==========================================
   
void findFewestStops(Graph *graph, SearchStack *history)
{
    int source, destination;

    if (!getRouteLocations(graph, &source, &destination))
        return;

    bfs(graph, source);

    if (graph->vertices[destination].dist == INF)
    {
        printf("\nNo route found between these locations.\n");
        return;
    }

    int distance = getParentPathDistance(graph, destination);
    long long seconds = distanceToSeconds(distance);
    char duration[40];
    formatDuration(seconds, duration, sizeof(duration));

    printf("\n========== ROUTE WITH FEWEST STOPS ==========\n");
    printf("From: %s\n", graph->vertices[source].locationName);
    printf("To:   %s\n", graph->vertices[destination].locationName);
    printf("Number of stops: %d\n", graph->vertices[destination].dist);
    printf("Walking distance: %d meters\n", distance);
    printf("Estimated walking time: %s\n", duration);
    printf("Route: ");
    printPath(graph, destination);
    printf("\n=============================================\n");

    recordSearch(history, graph->vertices[destination].locationName);
}

// ==========================================
// OPTION 5: SHORTEST DISTANCE (DIJKSTRA)
// ==========================================

void findShortestDistance(Graph *graph, SearchStack *history)
{
    int source, destination;

    if (!getRouteLocations(graph, &source, &destination))
        return;

    dijkstra(graph, source);

    if (graph->vertices[destination].dist == INF)
    {
        printf("\nNo route found between these locations.\n");
        return;
    }

    long long seconds = distanceToSeconds(graph->vertices[destination].dist);
    char duration[40];
    formatDuration(seconds, duration, sizeof(duration));

    printf("\n========== SHORTEST ROUTE ==========\n");
    printf("From: %s\n", graph->vertices[source].locationName);
    printf("To:   %s\n", graph->vertices[destination].locationName);
    printf("Total distance: %d meters\n", graph->vertices[destination].dist);
    printf("Estimated walking time: %s\n", duration);
    printf("Route: ");
    printPath(graph, destination);
    printf("\n===================================\n");

    recordSearch(history, graph->vertices[destination].locationName);
}

// ==========================================
// OPTION 6: RANK DESTINATIONS BY DISTANCE
// ==========================================

void rankDestinations(Graph *graph)
{
    char code[30];

    readLine("\nEnter starting location code: ", code, sizeof(code));
    int source = findLocationByCode(graph, code);

    if (source == -1)
    {
        printf("Location not found.\n");
        return;
    }

    dijkstra(graph, source);

    int ranked[MAX_LOCATIONS];
    int count = 0;

    for (int i = 0; i < graph->vCount; i++)
    {
        if (i != source && graph->vertices[i].dist != INF)
            ranked[count++] = i;
    }

    if (count == 0)
    {
        printf("No reachable destinations. Add paths first.\n");
        return;
    }

    if (!sortDestinations(graph, ranked, count))
    {
        printf("Unable to sort destinations (memory allocation failed).\n");
        return;
    }

    printf("\n========== DESTINATIONS BY DISTANCE ==========\n");
    printf("Starting point: %s\n\n", graph->vertices[source].locationName);
    printf("%-4s %-8s %-28s %-12s %-18s\n",
           "No.", "Code", "Location", "Distance", "Walking time");
    printf("--------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++)
    {
        int index = ranked[i];
        char locationCode[10];
        char duration[40];
        generateCode(index, locationCode);
        formatDuration(distanceToSeconds(graph->vertices[index].dist),
                       duration, sizeof(duration));

        printf("%-4d %-8s %-28s %-12d %-18s\n",
               i + 1, locationCode,
               graph->vertices[index].locationName,
               graph->vertices[index].dist, duration);
    }

    printf("==========================================================================\n");
}

// ==========================================
// OPTION 9: TIME-BASED CAMPUS TOUR PLANNER
// ==========================================

static int countBits(unsigned int value)
{
    int count = 0;
    while (value)
    {
        count += (int)(value & 1U);
        value >>= 1;
    }
    return count;
}

void planCampusTour(Graph *graph)
{
    char code[30];
    readLine("\nEnter starting location code: ", code, sizeof(code));
    int source = findLocationByCode(graph, code);

    if (source == -1)
    {
        printf("Starting location not found.\n");
        return;
    }

    int availableMinutes = readNumber("Available time (minutes): ");
    int visitMinutes = readNumber("Visit duration per location (minutes): ");

    if (availableMinutes <= 0 || visitMinutes <= 0)
    {
        printf("Both time values must be greater than zero.\n");
        return;
    }

    int destinationIndex[MAX_LOCATIONS];
    int m = 0;
    for (int i = 0; i < graph->vCount; i++)
    {
        if (i != source)
            destinationIndex[m++] = i;
    }

    if (m == 0)
    {
        printf("There are no other campus locations to visit.\n");
        return;
    }

    if (m > MAX_TOUR_DESTINATIONS)
    {
        printf("Tour planner supports up to %d destinations at a time.\n",
               MAX_TOUR_DESTINATIONS);
        return;
    }

    /* Build shortest-distance table between every pair of locations. */
    int *distance = malloc((size_t)graph->vCount * graph->vCount * sizeof(int));
    if (distance == NULL)
    {
        printf("Not enough memory to calculate the tour.\n");
        return;
    }

    for (int i = 0; i < graph->vCount; i++)
    {
        dijkstra(graph, i);
        for (int j = 0; j < graph->vCount; j++)
            distance[i * graph->vCount + j] = graph->vertices[j].dist;
    }

    /* Exact subset dynamic programming: minimize time for each visited set
       and ending location, then choose the set with the most visits. */
    unsigned int states = 1U << m;
    size_t cells = (size_t)states * (size_t)m;
    const long long BIG_TIME = 0x3fffffffffffffffLL;

    long long *dp = malloc(cells * sizeof(*dp));
    int *previous = malloc(cells * sizeof(*previous));

    if (dp == NULL || previous == NULL)
    {
        printf("Not enough memory for the tour planner.\n");
        free(distance);
        free(dp);
        free(previous);
        return;
    }

    for (size_t i = 0; i < cells; i++)
    {
        dp[i] = BIG_TIME;
        previous[i] = -2;
    }

    long long budgetSeconds = (long long)availableMinutes * 60;
    long long visitSeconds = (long long)visitMinutes * 60;

    for (int j = 0; j < m; j++)
    {
        int meters = distance[source * graph->vCount + destinationIndex[j]];
        if (meters != INF)
        {
            long long travelSeconds = distanceToSeconds(meters);
            unsigned int mask = 1U << j;
            size_t cell = (size_t)mask * m + j;
            dp[cell] = travelSeconds + visitSeconds;
            previous[cell] = -1;
        }
    }

    for (unsigned int mask = 1; mask < states; mask++)
    {
        for (int last = 0; last < m; last++)
        {
            if (!(mask & (1U << last)))
                continue;

            size_t currentCell = (size_t)mask * m + last;
            if (dp[currentCell] == BIG_TIME || dp[currentCell] > budgetSeconds)
                continue;

            int from = destinationIndex[last];

            for (int next = 0; next < m; next++)
            {
                if (mask & (1U << next))
                    continue;

                int to = destinationIndex[next];
                int meters = distance[from * graph->vCount + to];
                if (meters == INF)
                    continue;

                long long candidate = dp[currentCell] +
                                      distanceToSeconds(meters) + visitSeconds;
                if (candidate > budgetSeconds)
                    continue;

                unsigned int nextMask = mask | (1U << next);
                size_t nextCell = (size_t)nextMask * m + next;

                if (candidate < dp[nextCell])
                {
                    dp[nextCell] = candidate;
                    previous[nextCell] = last;
                }
            }
        }
    }

    int bestCount = 0;
    long long bestTime = 0;
    unsigned int bestMask = 0;
    int bestLast = -1;

    for (unsigned int mask = 1; mask < states; mask++)
    {
        int visitedCount = countBits(mask);
        for (int last = 0; last < m; last++)
        {
            if (!(mask & (1U << last)))
                continue;

            long long value = dp[(size_t)mask * m + last];
            if (value == BIG_TIME || value > budgetSeconds)
                continue;

            if (visitedCount > bestCount ||
                (visitedCount == bestCount && value < bestTime))
            {
                bestCount = visitedCount;
                bestTime = value;
                bestMask = mask;
                bestLast = last;
            }
        }
    }

    printf("\n========== TIME-BASED CAMPUS TOUR ==========\n");
    printf("Starting point: %s\n", graph->vertices[source].locationName);
    printf("Available time: %d minutes\n", availableMinutes);
    printf("Visit duration per location: %d minutes\n", visitMinutes);
    printf("Assumed walking speed: %.0f meters/minute (adjustable estimate)\n",
           WALKING_SPEED_M_PER_MIN);

    if (bestCount == 0)
    {
        printf("No other location fits within the available time.\n");
    }
    else
    {
        int *route = malloc((size_t)bestCount * sizeof(*route));
        if (route == NULL)
        {
            printf("Unable to display the itinerary (memory allocation failed).\n");
        }
        else
        {
            unsigned int mask = bestMask;
            int last = bestLast;
            for (int position = bestCount - 1; position >= 0; position--)
            {
                route[position] = last;
                int oldLast = previous[(size_t)mask * m + last];
                mask ^= (1U << last);
                last = oldLast;
            }

            int current = source;
            long long totalSeconds = 0;
            int totalMeters = 0;

            printf("\nSuggested itinerary (%d location%s):\n",
                   bestCount, bestCount == 1 ? "" : "s");

            for (int position = 0; position < bestCount; position++)
            {
                int next = destinationIndex[route[position]];
                int meters = distance[current * graph->vCount + next];
                long long travelSeconds = distanceToSeconds(meters);
                totalSeconds += travelSeconds + visitSeconds;
                totalMeters += meters;

                char travelText[40];
                formatDuration(travelSeconds, travelText, sizeof(travelText));

                char locationCode[10];
                generateCode(next, locationCode);

                printf("%d. %s (%s)\n", position + 1,
                       graph->vertices[next].locationName, locationCode);
                printf("   Travel: %d meters, %s | Visit: %d minutes\n",
                       meters, travelText, visitMinutes);
                current = next;
            }

            char totalText[40];
            formatDuration(totalSeconds, totalText, sizeof(totalText));
            printf("\nTotal walking distance: %d meters\n", totalMeters);
            printf("Total planned time: %s\n", totalText);
            printf("Unused time: %lld seconds\n", budgetSeconds - totalSeconds);
            free(route);
        }
    }

    printf("============================================\n");

    free(distance);
    free(dp);
    free(previous);
}

// ==========================================
// OPTION 9: RANK DESTINATIONS BY ESTIMATED TIME
// ==========================================

void rankDestinationsByTime(Graph *graph)
{
    char code[30];

    readLine("\nEnter starting location code: ",
             code, sizeof(code));

    int source = findLocationByCode(graph, code);

    if (source == -1)
    {
        printf("Location not found.\n");
        return;
    }

    if (!dijkstraByTime(graph, source))
    {
        printf("Unable to calculate estimated travel times.\n");
        return;
    }

    MinHeap ranked;
    minHeapInit(&ranked);

    for (int i = 0; i < graph->vCount; i++)
    {
        if (i != source && graph->vertices[i].dist != INF &&
            !minHeapPush(&ranked, graph->vertices[i].dist, i))
        {
            minHeapDestroy(&ranked);
            printf("Unable to rank destinations: heap allocation failed.\n");
            return;
        }
    }

    printf("\n========== DESTINATIONS BY ESTIMATED TIME ==========\n");
    printf("Starting point: %s\n\n",
           graph->vertices[source].locationName);

    if (minHeapIsEmpty(&ranked))
    {
        printf("No reachable destinations with time estimates. "
               "Add paths first.\n");
        minHeapDestroy(&ranked);
        return;
    }

    HeapItem item;
    int rank = 1;
    while (minHeapPop(&ranked, &item))
    {
        char locationCode[10];
        generateCode(item.value, locationCode);

        printf("%d. %-8s | %-30s | %d minutes\n",
               rank++,
               locationCode,
               graph->vertices[item.value].locationName,
               item.priority);
    }

    minHeapDestroy(&ranked);
    printf("=====================================================\n");
}

// ==========================================
// OPTION 7: SEARCH HISTORY
// ==========================================

void viewSearchHistory(SearchStack *history)
{
    printf("\n========== SEARCH HISTORY ==========\n");

    if (isStackEmpty(history))
    {
        printf("No search history available.\n");
        return;
    }

    displaySearchHistory(history);

    printf("====================================\n");
}

// ==========================================
// OPTION 8A: ADD LOCATION
// ==========================================

void addNewLocation(Graph *graph, AVL *tree)
{
    char name[MAX_NAME_LEN];

    readLine("\nEnter new location name: ",
             name, sizeof(name));

    if (name[0] == '\0')
    {
        printf("Location name cannot be empty.\n");
        return;
    }

    if (avlContains(tree, name))
    {
        printf("This location already exists.\n");
        return;
    }

    if (graph->vCount >= graph->capacity)
    {
        printf("Maximum location capacity reached.\n");
        return;
    }

    int index = addVertex(graph, name);

    if (index == -1)
    {
        printf("Unable to add location.\n");
        return;
    }

    if (!avlInsert(tree, name, index))
    {
        printf("Warning: Location was added to the graph, "
               "but AVL registration failed.\n");
        printf("Please report this issue before using name search.\n");
        return;
    }

    char code[10];
    generateCode(index, code);

    printf("\nLocation successfully added!\n");
    printf("Assigned code: %s\n", code);
    printf("Location name: %s\n", name);
    printf("Remember to add paths to this location.\n");
}

// ==========================================
// OPTION 8B: ADD PATH
// ==========================================

void addNewPath(Graph *graph)
{
    char sourceCode[30];
    char destinationCode[30];

    readLine("\nEnter first location code: ",
             sourceCode, sizeof(sourceCode));

    int source = findLocationByCode(graph, sourceCode);

    if (source == -1)
    {
        printf("First location not found.\n");
        return;
    }

    readLine("Enter second location code: ",
             destinationCode, sizeof(destinationCode));

    int destination = findLocationByCode(graph, destinationCode);

    if (destination == -1)
    {
        printf("Second location not found.\n");
        return;
    }

    if (source == destination)
    {
        printf("Please choose two different locations.\n");
        return;
    }

    int distance = readNumber("Enter walking distance in meters: ");

    if (distance <= 0)
    {
        printf("Distance must be greater than zero.\n");
        return;
    }

    int estimatedTime = readNumber("Enter estimated travel time in minutes: ");

    if (estimatedTime <= 0 || estimatedTime >= INF)
    {
        printf("Estimated travel time must be between 1 and %d minutes.\n",
               INF - 1);
        return;
    }

    if (addEdgeWithTime(graph, source, destination, distance, estimatedTime))
    {
        printf("\nPath successfully added!\n");
        printf("%s -> %s\n",
               graph->vertices[source].locationName,
               graph->vertices[destination].locationName);
        printf("Distance: %d meters\n", distance);
        printf("Estimated time: %d minutes\n", estimatedTime);
    }
    else
    {
        printf("Unable to add path. It may already exist.\n");
    }
}

// ==========================================
// OPTION 8: ADD LOCATION OR PATH
// ==========================================

void addLocationOrPath(Graph *graph, AVL *tree)
{
    int choice;

    do
    {
        printf("\n========== ADD LOCATION OR PATH ==========\n");
        printf("1. Add new location\n");
        printf("2. Add path between locations\n");
        printf("0. Back to main menu\n");

        choice = readNumber("Choice: ");

        switch (choice)
        {
            case 1:
                addNewLocation(graph, tree);
                break;

            case 2:
                addNewPath(graph);
                break;

            case 0:
                printf("Returning to main menu...\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 0);
}

// ==========================================
// MAIN PROGRAM
// ==========================================

int main(void)
{
    clock_t time_req;
    Graph *campus = createGraph(MAX_LOCATIONS, 0);
    AVL *locationTree = createAVL();

    SearchStack history;
    initStack(&history);

    if (campus == NULL || locationTree == NULL)
    {
        printf("Error initializing Campus Navigation System.\n");

        freeGraph(&campus);
        freeAVL(&locationTree);

        return 1;
    }

    if (!initializeCampus(campus, locationTree))
    {
        printf("Error loading campus locations.\n");

        freeGraph(&campus);
        freeAVL(&locationTree);

        return 1;
    }

    printf("\nCampus locations loaded: %d\n", campus->vCount);

    loadSearchHistory(&history, HISTORY_FILE);

    int choice;

    do
    {
        printf("\n========== CAMPUS NAVIGATION ==========\n");
        printf("1. List all locations\n");
        printf("2. Search location by name\n");
        printf("3. Search location by code\n");
        printf("4. Find route with fewest stops\n");
        printf("5. Find shortest route by distance\n");
        printf("6. Rank destinations by distance\n");
        printf("7. View search history\n");
        printf("8. Add location or path\n");
        printf("9. Rank destinations by estimated time\n");
        printf("10. Plan campus tour by available time\n");
        printf("0. Save and exit\n");
        printf("=======================================\n");

        choice = readNumber("Choice: ");

        switch (choice)
        {
            case 1:
                listLocations(campus);
                break;

            case 2:
                searchByName(campus, locationTree, &history);
                break;

            case 3:
                searchByCode(campus, &history);
                break;

            case 4:
                findFewestStops(campus, &history);
                break;

            case 5:
                findShortestDistance(campus, &history);
                break;

            case 6:
                rankDestinations(campus);
                break;

            case 7:
                viewSearchHistory(&history);
                break;

            case 8:
                addLocationOrPath(campus, locationTree);
                break;

            case 9:
                rankDestinationsByTime(campus);
                break;

            case 10:
                planCampusTour(campus);
                break;

            case 0:
                printf("\nSaving search history...\n");
                saveSearchHistory(&history, HISTORY_FILE);
                printf("Exiting Campus Navigation System. Goodbye!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 0);

    freeGraph(&campus);
    freeAVL(&locationTree);

    return 0;
}
