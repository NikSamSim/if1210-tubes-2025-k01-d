#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "adt.h"
#include "boolean.h"
#include "function.h"

#define IDX_TOP(s) (s).idx_top
#define DATA_TOP(s) (s).data[(s).idx_top]

void createStack(Stack *s)
{
    IDX_TOP(*s) = IDX_UNDEFF;
}

int lengthStack(Stack *s)
{
    return s->idx_top + 1;
}

boolean isStackEmpty(Stack *s)
{
    return IDX_TOP(*s) == IDX_UNDEFF;
}

boolean isStackFull(Stack *s)
{
    return IDX_TOP(*s) == MAX_STACK - 1;
}

void push(Stack *s, Obat val)
{
    if (!isStackFull(s))
    {
        Obat *newObat = (Obat *)malloc(sizeof(Obat));
        if (newObat != NULL)
        {
            *newObat = val;
            s->idx_top++;
            s->data[s->idx_top] = newObat;
        }
    }
}

void pop(Stack *s, Obat *o)
{
    if (!isStackEmpty(s))
    {
        o->id = s->data[s->idx_top]->id;
        strcpy(o->nama, s->data[s->idx_top]->nama);
        s->data[s->idx_top] = NULL;
        s->idx_top--;
    }
}

Obat peek(Stack *s)
{
    Obat kosong = {0, ""};
    if (!isStackEmpty(s))
    {
        return *(s->data[s->idx_top]);
    }
    return kosong;
}

void copyStack(Stack in, Stack *out)
{
    if (!isStackEmpty(&in))
    {
        out->idx_top = in.idx_top;
        for (int i = 0; i <= in.idx_top; i++)
        {
            out->data[i] = in.data[i];
        }
    }
}

void reverseStack(Stack *s)
{
    if (isStackEmpty(s))
        return;

    int n = s->idx_top + 1;

    for (int i = 0; i < n / 2; i++)
    {
        Obat *temp = s->data[i];
        s->data[i] = s->data[n - i - 1];
        s->data[n - i - 1] = temp;
    }
}

void listToStack(ListObat *l, Stack *s)
{
    // Menghasilkan stack dengan elemen paling atas adalah elemen terakhir list
    if (isStackEmpty(s))
    {
        for (int i = l->jumlah - 1; i >= 0; i--)
        {
            push(s, l->data[i]);
        }
    }
}

void stacktoList(Stack *s, ListObat *l)
{
    Stack s_copy;
    createStack(&s_copy);
    copyStack(*s, &s_copy); // Salin stack agar tidak merusak stack asli

    Obat temp;
    Stack s_reversed;
    createStack(&s_reversed);

    // Balik dulu stack supaya obat di dasar jadi pertama di list
    while (!isStackEmpty(&s_copy))
    {
        pop(&s_copy, &temp);
        push(&s_reversed, temp);
    }

    // Masukkan ke list dari bawah stack (urutan minum pertama)
    while (!isStackEmpty(&s_reversed))
    {
        pop(&s_reversed, &temp);
        insertLastListObat(l, &temp);
    }
}

void printStack(Stack *s)
{
    if (isStackEmpty(s))
    {
        printf("Stack kosong.\n");
        return;
    }

    printf("Isi stack (atas ke bawah):\n");
    for (int i = s->idx_top; i >= 0; i--)
    {
        if (s->data[i] != NULL)
        {
            printf("- ID: %d, Nama: %s\n", s->data[i]->id, s->data[i]->nama);
        }
    }
}

int compareStack(Stack *s_perut, Stack *s_obat)
{
    int kesalahan = 0;

    Stack s_copy_perut;
    createStack(&s_copy_perut);
    copyStack(*s_perut, &s_copy_perut);

    Stack s_copy_obat;
    createStack(&s_copy_obat);
    copyStack(*s_obat, &s_copy_obat);

    while (!isStackEmpty(&s_copy_perut) && !isStackEmpty(&s_copy_obat))
    {
        Obat obat_diperut;
        pop(&s_copy_perut, &obat_diperut);
        Obat obat_dokter;
        pop(&s_copy_obat, &obat_dokter);

        if (obat_diperut.id != obat_dokter.id)
        {
            kesalahan++;
        }
    }

    return kesalahan;
}

void freeStack(Stack *s)
{
    s->idx_top = IDX_UNDEFF;
}
