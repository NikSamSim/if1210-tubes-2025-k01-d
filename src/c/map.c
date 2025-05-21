#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

#define MAP_DATA(m) ((m).data)
#define MAP_COUNT(m) ((m).count)
#define MAPENTRY_KEY(e) ((e).key)
#define MAPENTRY_VALUES(e) ((e).values)
#define MAPENTRY_VALUESCOUNT(e) ((e).values_count)

void createMap(Map *m)
{
    MAP_COUNT(*m) = 0;
    for (int i = 0; i < MAX_MAP; i++)
    {
        MAPENTRY_KEY(MAP_DATA(*m)[i]) = NULL;
        MAPENTRY_VALUES(MAP_DATA(*m)[i]) = NULL;
    }
}

boolean isMapFull(Map *m)
{
    return MAP_COUNT(*m) == MAX_MAP;
}

boolean isMapEmpty(Map *m)
{
    return MAP_COUNT(*m) == 0;
}

int searchInMap(Map *m, const char *key)
{
    for (int i = 0; i < MAP_COUNT(*m); i++)
    {
        if (strcmp(MAPENTRY_KEY(MAP_DATA(*m)[i]), key) == 0)
        {
            return i;
        }
    }
    return -1;
}

char **getValues(Map *m, const char *key, int *valuesofkey_count)
{
    for (int i = 0; i < MAP_COUNT(*m); i++)
    {
        if (strcmp(MAPENTRY_KEY(MAP_DATA(*m)[i]), key) == 0)
        {
            *valuesofkey_count = MAPENTRY_VALUESCOUNT(MAP_DATA(*m)[i]);
            return MAPENTRY_VALUES(MAP_DATA(*m)[i]);
        }
    }
    *valuesofkey_count = 0;
    return NULL;
}

void insertMap(Map *m, const char *key, const char *value)
{
    if (isMapFull(m))
    {
        printf("Map penuh, tidak dapat melakukan insert!\n");
        return;
    }

    int found = searchInMap(m, key);
    if (found == -1)
    {
        int idx = MAP_COUNT(*m);
        MAPENTRY_KEY(MAP_DATA(*m)[idx]) = strdup(key);

        MAPENTRY_VALUESCOUNT(MAP_DATA(*m)[idx]) = 1;
        MAPENTRY_VALUES(MAP_DATA(*m)[idx]) = malloc(sizeof(char *));
        MAPENTRY_VALUES(MAP_DATA(*m)[idx])
        [0] = strdup(value);

        MAP_COUNT(*m)
        ++;
    }
    else
    {
        int current_count = MAPENTRY_VALUESCOUNT(MAP_DATA(*m)[found]);
        char **current_values = MAPENTRY_VALUES(MAP_DATA(*m)[found]);

        char **new_values = malloc(sizeof(char *) * (current_count + 1));

        for (int i = 0; i < current_count; i++)
        {
            new_values[i] = current_values[i];
        }

        new_values[current_count] = strdup(value);

        free(current_values);

        MAPENTRY_VALUES(MAP_DATA(*m)[found]) = new_values;
        MAPENTRY_VALUESCOUNT(MAP_DATA(*m)[found]) = current_count + 1;
    }
}

void freeMap(Map *m)
{
    for (int i = 0; i < MAP_COUNT(*m); i++)
    {
        free(MAPENTRY_KEY(MAP_DATA(*m)[i]));
        for (int j = 0; j < MAPENTRY_VALUESCOUNT(MAP_DATA(*m)[i]); j++)
        {
            free(MAPENTRY_VALUES(MAP_DATA(*m)[i])[j]);
        }
        free(MAPENTRY_VALUES(MAP_DATA(*m)[i]));
    }
    MAP_COUNT(*m) = 0;
}