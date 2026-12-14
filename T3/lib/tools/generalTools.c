#include "../../include/generalTools.h"





void consume_trash(FILE* arquivo, int quantidade)
{
    if (quantidade > 0)
        fseek(arquivo, quantidade, SEEK_CUR);
}
