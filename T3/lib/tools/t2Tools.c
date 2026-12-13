#include "../../include/generalTools.h"
#include "../../include/t2Tools.h"

t2HeaderReg t2_header_init()
{
    t2HeaderReg header;

    header.status = '0';
    header.topoPilha = -1;
    header.proxOff = 0;
    header.nroRegRem = 0;
    header.nroPoPs = 0;

    return header;
}

int t2_header_read(t2HeaderReg* header, FILE* arquivoEntrada)
{
    if (fread(&header->status, sizeof(char), 1, arquivoEntrada) != 1 ||
        fread(&header->topoPilha, sizeof(long long int), 1, arquivoEntrada) != 1 ||
        fread(&header->proxOff, sizeof(long long int), 1, arquivoEntrada) != 1 ||
        fread(&header->nroRegRem, sizeof(int), 1, arquivoEntrada) != 1 ||
        fread(&header->nroPoPs, sizeof(int), 1, arquivoEntrada) != 1)
        return 0;

    return header->status == '1';
}

int t2_read_func_init(char* arquivo, FILE** f, t2HeaderReg* header)
{
    *f = fopen(arquivo, "rb");
    if (*f == NULL)
        return 0;

    if (!t2_header_read(header, *f)) {
        fclose(*f);
        *f = NULL;
        return 0;
    }
    return 1;
}