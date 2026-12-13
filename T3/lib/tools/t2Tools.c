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

t2MinHeap *t2_min_heap_create(int capacity) {

    t2MinHeap *heap = (t2MinHeap*)malloc(sizeof(t2MinHeap));

    if(!heap) return NULL;

    heap->data = (t2DataReg*)malloc((capacity + 1) * sizeof(t2DataReg));
    heap->size = 0;
    heap->capacity = capacity;

    return heap;
}

void t2_min_heap_insert(t2MinHeap *heap, t2DataReg reg, argsOrd* args, int n) {

    if(heap->size >= heap->capacity) {

        heap->capacity *= 2;
        heap->data = (t2DataReg*)realloc(heap->data, (heap->capacity + 1) * sizeof(t2DataReg));
    }

    int i = ++(heap->size);
    heap->data[i] = reg;

    while(i > 1 && t1Ord(&heap->data[i], &heap->data[i/2], args, n) < 0) {

        t2DataReg aux = heap->data[i];
        heap->data[i] = heap->data[i/2];
        heap->data[i/2] = aux;

        i = i/2;
    }
}

t2DataReg t2_min_heap_extract(t2MinHeap *heap, argsOrd* args, int n) {

    t2DataReg smallest = heap->data[1];

    heap->data[1] = heap->data[heap->size];
    heap->size--;

    int i = 1;
    while (2 * i <= heap->size) {

        int leftBranch = 2 * i;
        int rightBranch = 2 * i + 1;
        int smallerBranch = leftBranch;

        if (rightBranch <= heap->size &&
            t2Cmp(&heap->data[rightBranch], &heap->data[leftBranch], args, n) < 0) {

            smallerBranch = rightBranch;
        }

        if (t2Cmp(&heap->data[i], &heap->data[smallerBranch], args, n) <= 0)
            break;

        t2DataReg temp = heap->data[i];
        heap->data[i] = heap->data[smallerBranch];
        heap->data[smallerBranch] = temp;

        i = smallerBranch;
    }

    return smallest;
}


int t2Ord(const t2DataReg *a, const t2DataReg *b, const argsOrd *args, int n) {

    for (int i = 0; i < n; i++) {

        int cmp = 0;

        switch (args[i].fieldMode) {

            case 1:
                cmp = intCmp(a->idPoPs, b->idPoPs);
                break;

            case 2:
                cmp = abbCmp(a->siglaPais, b->siglaPais);
                break;

            case 3:
                cmp = strCmp(a->nomePops, b->nomePops);
                break;

            case 4:
                cmp = strCmp(a->nomePais, b->nomePais);
                break;

            default:
                break;
        }

        if (cmp != 0) return cmp;
    }
    return 0;
}

int t2FileOrd(const char *arqEntrada, const char *arqSaida, argsOrd* args, int n) {

    for (int i = 0; i < n; i++) {

        args[i].fieldMode = t2_get_search_mode(args[i].fieldName);
        if (args[i].fieldMode == 0)
            return 0;
    }

    FILE *fEntrada = NULL;
    t2HeaderReg header;
    if (!t2_read_func_init((char *)arqEntrada, &fEntrada, &header))
        return 0;

    FILE *fSaida = fopen(arqSaida, "wb");
    if (!fSaida) {
        fclose(fEntrada);
        return 0;
    }

    int capacity = (header.nroPoPs > 0) ? header.nroPoPs : 16;
    t2MinHeap *heap = t2_min_heap_create(capacity);
    t2DataReg reg;

    while (t2_data_read(&reg, fEntrada) != 0) {
        if (reg.removido == '0') {
            t2_inserirHeap(heap, reg, args, n);
        } else {
            t2_free_data_reg(&reg);
        }
    }
    fclose(fEntrada);

    t2HeaderReg outHeader = t2_header_init();
    t2_header_write(&outHeader, fSaida);

    while (heap->size > 0) {

        t2DataReg smallest = t2_min_heap_extract(heap, args, n);
        smallest.removido = '0';
        smallest.encadeamentoLista = -1;
        t2_contaTam(&smallest);

        t2_data_write(&smallest, fSaida);
        outHeader.nroPoPs++;
        t2_free_data_reg(&smallest);
    }

    outHeader.proxOff = ftell(fSaida);
    outHeader.status = '1';
    outHeader.topoPilha = -1;
    outHeader.nroRegRem = 0;

    fseek(fSaida, 0, SEEK_SET);
    t2_header_write(&outHeader, fSaida);

    fclose(fSaida);
    free(heap->data);
    free(heap);

    return 1;
}