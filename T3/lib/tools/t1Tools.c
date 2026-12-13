#include "../../include/t1Tools.h"

t1HeaderReg t1_header_init()
{
    t1HeaderReg header;

    header.status = '0';
    header.topoPilha = -1;
    header.proxRRN = 0;
    header.nroRegRem = 0;
    header.nroPares = 0;

    return header;
}

int t1_header_read(t1HeaderReg* header, FILE* arquivoEntrada)
{
    if (fread(&header->status, sizeof(char), 1, arquivoEntrada) != 1 ||
        fread(&header->topoPilha, sizeof(int), 1, arquivoEntrada) != 1 ||
        fread(&header->proxRRN, sizeof(int), 1, arquivoEntrada) != 1 ||
        fread(&header->nroRegRem, sizeof(int), 1, arquivoEntrada) != 1 ||
        fread(&header->nroPares, sizeof(int), 1, arquivoEntrada) != 1)
        return 0;
        
    return header->status == '1';
}

int t1_read_func_init(char* arquivo, FILE** f, t1HeaderReg* header)
{
    *f = fopen(arquivo, "rb");
    if (*f == NULL)
        return 0;

    if (!t1_header_read(header, *f)) {
        fclose(*f);
        *f = NULL;
        return 0;
    }
    return 1;
}

void t1_data_write(const t1DataReg* data, FILE* arquivoSaida)
{
    fwrite(&data->removido, sizeof(char), 1, arquivoSaida);
    fwrite(&data->encadeamentoPilha, sizeof(int), 1, arquivoSaida);
    fwrite(&data->idPoPs, sizeof(int), 1, arquivoSaida);
    fwrite(&data->idPoPsConectado, sizeof(int), 1, arquivoSaida);
    fwrite(&data->velocidade, sizeof(int), 1, arquivoSaida);
    fwrite(&data->unidadeMedida, sizeof(char), 1, arquivoSaida);
}

int t1_get_search_mode(char* nomeCampo) 
{
    if (strcmp(nomeCampo, "idPoPs") == 0) return 1;
    if (strcmp(nomeCampo, "idPoPsConectado") == 0) return 2;
    if (strcmp(nomeCampo, "velocidade") == 0) return 3;
    if (strcmp(nomeCampo, "unidadeMedida") == 0) return 4;
    return 0;
}

t1MinHeap *t1_min_heap_create(int capacity) {

    t1MinHeap *heap = (t1MinHeap*)malloc(sizeof(t1MinHeap));

    if(!heap) return NULL;

    heap->data = (t1DataReg*)malloc((capacity + 1) * sizeof(t1DataReg));
    heap->size = 0;
    heap->capacity = capacity;

    return heap;
}

void t1_min_heap_insert(t1MinHeap *heap, t1DataReg reg, char **criterios, int n) {

    if(heap->size >= heap->capacity) {

        heap->capacity *= 2;
        heap->data = (t1DataReg*)realloc(heap->data, (heap->capacity + 1) * sizeof(t1DataReg));
    }

    int i = ++(heap->size);
    heap->data[i] = reg;

    while(i > 1 && t1Ord(&heap->data[i], &heap->data[i/2], criterios, n) < 0) {

        t1DataReg aux = heap->data[i];
        heap->data[i] = heap->data[i/2];
        heap->data[i/2] = aux;

        i = i/2;
    }
}

t1DataReg t1_min_heap_extract(t1MinHeap *heap, char **criterios, int n) {

    t1DataReg smallest = heap->data[1];

    heap->data[1] = heap->data[heap->size];
    heap->size--;

    int i = 1;
    while (2 * i <= heap->size) {

        int leftBranch = 2 * i;
        int rightBranch = 2 * i + 1;
        int smallerBranch = leftBranch;

        if (rightBranch <= heap->size &&
            t1Cmp(&heap->data[rightBranch], &heap->data[leftBranch], criterios, n) < 0) {

            smallerBranch = rightBranch;
        }

        if (t1Cmp(&heap->data[i], &heap->data[smallerBranch], criterios, n) <= 0)
            break;

        t1DataReg temp = heap->data[i];
        heap->data[i] = heap->data[smallerBranch];
        heap->data[smallerBranch] = temp;

        i = smallerBranch;
    }

    return smallest;
}

int t1Ord(const t1DataReg *a, const t1DataReg *b, const argsOrd* args, int n) {

    for (int i = 0; i < n; i++) {
        int cmp = 0;
        switch (args[i].fieldMode) {

            case 1:
                cmp = intCmp(a->idPoPs, b->idPoPs);
                break;

            case 2:
                cmp = intCmp(a->idPoPsConectado, b->idPoPsConectado);
                break;

            case 3:
                cmp = intCmp(a->velocidade, b->velocidade);
                break;

            case 4:
                cmp = charCmp(a->unidadeMedida, b->unidadeMedida);
                break;

            default:
                break;
        }

        if (cmp != 0) return cmp;
    }
    return 0;
}

int t1FileOrd(const char* arqEntrada, const char* arqSaida, argsOrd *args, int n) {

    for (int i = 0; i < n; i++) {

        args[i].fieldMode = t1_get_search_mode(args[i].fieldName);
        if (args[i].fieldMode == 0)
            return 0;
    }

    FILE *fEntrada = NULL;
    t1HeaderReg header;
    if (!t1_read_func_init((char *)arqEntrada, &fEntrada, &header))
        return 0;

    FILE *fSaida = fopen(arqSaida, "wb");
    if (!fSaida) {
        fclose(fEntrada);
        return 0;
    }

    int capacity = (header.nroPares > 0) ? header.nroPares : 16;
    t1MinHeap *heap = t1_min_heap_create(capacity);
    t1DataReg reg;

    while (t1_data_read(&reg, fEntrada) != 0) {
        if (reg.removido == '0')
            t1_inserirHeap(heap, reg, args, n);
    }
    fclose(fEntrada);

    t1HeaderReg outHeader = t1_header_init();
    t1_header_write(&outHeader, fSaida);

    while (heap->size > 0) {
        t1DataReg smallest = t1_min_heap_extract(heap, args, n);
        smallest.removido = '0';
        smallest.encadeamentoPilha = -1;

        t1_data_write(&smallest, fSaida);
        outHeader.proxRRN++;
        outHeader.nroPares++;
    }

    outHeader.status = '1';
    outHeader.topoPilha = -1;
    outHeader.nroRegRem = 0;

    fseek(fSaida, 0, SEEK_SET);
    t1_header_write(&outHeader, fSaida);

    fclose(fSaida);
    free(heap->data);
    free(heap);

    return 1;
}