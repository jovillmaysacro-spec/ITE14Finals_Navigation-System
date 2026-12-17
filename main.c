
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "graph.c"
#include "avl.c"
#include "stack.c"
#include "fileio.c"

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

        if (input[0] != '\0' && *end == '\0')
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
    {
        return;
    }

    bfs(graph, source);

    if (graph->vertices[destination].dist == INF)
    {
        printf("\nNo route found between these locations.\n");
        return;
    }

    printf("\n========== ROUTE WITH FEWEST STOPS ==========\n");

    printf("From: %s\n", graph->vertices[source].locationName);
    printf("To:   %s\n", graph->vertices[destination].locationName);

    printf("Number of stops: %d\n",
           graph->vertices[destination].dist);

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
    {
        return;
    }

    dijkstra(graph, source);

    if (graph->vertices[destination].dist == INF)
    {
        printf("\nNo route found between these locations.\n");
        return;
    }

    printf("\n========== SHORTEST ROUTE ==========\n");

    printf("From: %s\n", graph->vertices[source].locationName);
    printf("To:   %s\n", graph->vertices[destination].locationName);

    printf("Total distance: %d meters\n",
           graph->vertices[destination].dist);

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

    readLine("\nEnter starting location code: ",
             code, sizeof(code));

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
        {
            ranked[count++] = i;
        }
    }

    // Sort destinations by shortest distance.
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (graph->vertices[ranked[j]].dist >
                graph->vertices[ranked[j + 1]].dist)
            {
                int temp = ranked[j];
                ranked[j] = ranked[j + 1];
                ranked[j + 1] = temp;
            }
        }
    }

    printf("\n========== DESTINATIONS BY DISTANCE ==========\n");
    printf("Starting point: %s\n\n",
           graph->vertices[source].locationName);

    if (count == 0)
    {
        printf("No reachable destinations. Add paths first.\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        int index = ranked[i];

        char locationCode[10];
        generateCode(index, locationCode);

        printf("%d. %-8s | %-30s | %d meters\n",
               i + 1,
               locationCode,
               graph->vertices[index].locationName,
               graph->vertices[index].dist);
    }

    printf("===============================================\n");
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

    if (addEdge(graph, source, destination, distance))
    {
        printf("\nPath successfully added!\n");
        printf("%s -> %s\n",
               graph->vertices[source].locationName,
               graph->vertices[destination].locationName);
        printf("Distance: %d meters\n", distance);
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
