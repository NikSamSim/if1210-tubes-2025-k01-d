#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

void createLinkedListInt(LinkedListInt **L, int info)
{
    *L = (LinkedListInt *)malloc(sizeof(LinkedListInt));
    (*L)->infoint = info;
    (*L)->next = NULL;
}

boolean isLinkedListIntEmpty(LinkedListInt *L)
{
    return L == NULL;
}

void freeLinkedListInt(LinkedListInt *L)
{
    LinkedListInt *temp;
    while (L != NULL)
    {
        temp = L;
        L = L->next;
        free(temp);
    }
}

int indexofLinkedListInt(LinkedListInt *L, int value)
{
    int idx = 0;
    while (L != NULL && L->infoint != value)
    {
        L = L->next;
        idx++;
    }
    if (L != NULL)
    {
        return idx;
    }
    else
    {
        return IDX_UNDEFF;
    }
}

int lengthLinkedListInt(LinkedListInt *L)
{
    int length = 0;
    while (L != NULL)
    {
        L = L->next;
        length++;
    }
    return length;
}

int getElementAtLinkedListInt(LinkedListInt *L, int idx)
{
    while (L != NULL && idx--)
    {
        L = L->next;
    }
    if (L == NULL)
    {
        return 0;
    }
    else
    {
        return L->infoint;
    }
}

void setElementAtLinkedListInt(LinkedListInt *L, int idx, int value)
{
    while (L != NULL && idx--)
    {
        L = L->next;
    }
    if (L != NULL)
    {
        L->infoint = value;
    }
}

void insertFirstLinkedListInt(LinkedListInt **L, int value)
{
    LinkedListInt *newNode;
    createLinkedListInt(&newNode, value);
    newNode->next = *L;
    *L = newNode;
}

void insertLastLinkedListInt(LinkedListInt **L, int value)
{
    LinkedListInt *newNode;
    createLinkedListInt(&newNode, value);
    if (isLinkedListIntEmpty(*L))
    {
        *L = newNode;
    }
    else
    {
        LinkedListInt *temp = *L;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void insertAtLinkedListInt(LinkedListInt **L, int value, int idx)
{
    if (idx == 0)
    {
        insertFirstLinkedListInt(L, value);
    }
    else
    {
        LinkedListInt *newNode;
        createLinkedListInt(&newNode, value);
        LinkedListInt *temp = *L;
        for (int i = 0; i < idx - 1 && temp != NULL; i++)
        {
            temp = temp->next;
        }
        if (temp != NULL)
        {
            newNode->next = temp->next;
            temp->next = newNode;
        }
    }
}

void deleteFirstLinkedListInt(LinkedListInt **L, int *value)
{
    if (!isLinkedListIntEmpty(*L))
    {
        LinkedListInt *temp = *L;
        *value = temp->infoint;
        *L = (*L)->next;
        free(temp);
    }
}

void deleteLastLinkedListInt(LinkedListInt **L, int *value)
{
    if (!isLinkedListIntEmpty(*L))
    {
        LinkedListInt *temp = *L;
        if (temp->next == NULL)
        {
            *value = temp->infoint;
            free(temp);
            *L = NULL;
        }
        else
        {
            while (temp->next != NULL)
            {
                temp = temp->next;
            }
            *value = temp->infoint;
            free(temp->next);
            temp->next = NULL;
        }
    }
}
void deleteAtLinkedListInt(LinkedListInt **L, int idx, int *value)
{
    if (L == NULL || *L == NULL)
    {
        // Linked list kosong, tidak bisa hapus
        return;
    }

    if (idx == 0)
    {
        deleteFirstLinkedListInt(L, value);
    }
    else
    {
        LinkedListInt *temp = *L;
        // Cari node sebelum idx
        for (int i = 0; i < idx - 1 && temp != NULL; i++)
        {
            temp = temp->next;
        }

        if (temp == NULL || temp->next == NULL)
        {
            // Index out of bound
            return;
        }

        LinkedListInt *toDelete = temp->next;
        if (value != NULL)
        {
            *value = toDelete->infoint;
        }
        temp->next = toDelete->next;
        free(toDelete);
    }
}
