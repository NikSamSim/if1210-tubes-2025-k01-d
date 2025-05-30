#include <stdlib.h>
#include "matrix_Denah.h"

char *dokterDiRuangan(Denah *d, int row, int col)
{
    return d->grid[row][col].dokter->data->username;
}

boolean isRuanganKosong(Denah *d, int row, int col)
{
    return (d->grid[row][col].dokter == NULL);
}

boolean isRuanganDitempatiDokterLain(Denah *d, int row, int col, const char *username)
{
    if (d->grid[row][col].dokter == NULL)
    {
        return FALSE;
    }
    return (strcmp(d->grid[row][col].dokter->data->username, username) != 0);
}