#include "ordenationTools.h"
#include "t1Tools.h"
#include "t2Tools.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

//Comparadores utilizados na ordenação.
//------------------------Comparadores------------------------
static int intCmp(int a, int b) {

    if((a == -1) && (b == -1))
        return 0;
    
    if(((a < b) && a != -1) || b == -1)
        return -1;

    if((a > b) || a == -1)
        return 1;

    return 0;
}

static int charCmp(const char a, const char b) {
    if (a == b) return 0;
    if (a == '$') return 1;
    if (b == '$') return -1;
    return (a < b) ? -1 : 1;
}

static int abbCmp(const char a[2], const char b[2]) {

    if((strncmp(a, "$$", 2) == 0) && (strncmp(b, "$$", 2) == 0))
        return 0;
    
    if(((strncmp(a, b, 2) < 0) && (strncmp(a, "$$", 2) != 0)) || (strncmp(b, "$$", 2) == 0))
        return -1;

    if((strncmp(a, b, 2) > 0) || strncmp(a, "$$", 2) == 0)
        return 1;

    return 0;
}

static int strCmp(const char* a, const char* b) {

    if((a[0] == '\0') && (b[0] == '\0'))
        return 0;
    
    if(((strcmp(a,b) < 0) && a[0] != '\0') || b[0] == '\0')
        return -1;
    
    if((strcmp(a,b) > 0) || a[0] == '\0')
        return 1;

    return 0;
}

//------------------------------------------------------------
argsOrd* determineArgsOrd(int n) {

    argsOrd* args = (argsOrd*)calloc(n, sizeof(argsOrd));
        if (args == NULL)
            return NULL;

    for (int i = 0; i < n; i++) {
        
        int m;
        char field[100];

        if (scanf("%d %99s", &m, field) != 2 || m < 1 || m > n) {
            free(args);
            return NULL;
        }

        args[m - 1].order = m;
        strcpy(args[m - 1].fieldName, field);
        args[m - 1].fieldMode = 0;
    }

    return args;
}

//----------------------------Search Mode----------------------------
static int t1_get_search_mode(char* nomeCampo) 
{
    if (strcmp(nomeCampo, "idPoPs") == 0) return 1;
    if (strcmp(nomeCampo, "idPoPsConectado") == 0) return 2;
    if (strcmp(nomeCampo, "velocidade") == 0) return 3;
    if (strcmp(nomeCampo, "unidadeMedida") == 0) return 4;
    return 0;
}

static int t2_get_search_mode(char* nomeCampo) 
{
    if (strcmp(nomeCampo, "idPoPs") == 0) return 1;
    if (strcmp(nomeCampo, "siglaPais") == 0) return 2;
    if (strcmp(nomeCampo, "nomePoPs") == 0) return 3;
    if (strcmp(nomeCampo, "nomePais") == 0) return 4;
    return 0;
}

//----------------------------------------------Ord----------------------------------------------
static int t1Ord(const t1DataReg *a, const t1DataReg *b, const argsOrd* args, int n) {
    //Compara os registros seguindo a ordem dos argumentos fornecidos.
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

static int t2Ord(const t2DataReg *a, const t2DataReg *b, const argsOrd *args, int n) {
    //Compara os registros seguindo a ordem dos argumentos fornecidos.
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

//----------------------------------------heap create----------------------------------------
static t1MinHeap *t1_min_heap_create(int capacity) {

    t1MinHeap *heap = (t1MinHeap*)malloc(sizeof(t1MinHeap));

    if(!heap) return NULL;

    heap->data = (t1DataReg*)malloc((capacity + 1) * sizeof(t1DataReg));
    heap->size = 0;
    heap->capacity = capacity;

    if(heap->data == NULL)
    {
        free(heap);
        return NULL;
    }

    return heap;
}

static t2MinHeap *t2_min_heap_create(int capacity) {

    t2MinHeap *heap = (t2MinHeap*)malloc(sizeof(t2MinHeap));

    if(!heap) return NULL;

    heap->data = (t2DataReg*)malloc((capacity + 1) * sizeof(t2DataReg));
    heap->size = 0;
    heap->capacity = capacity;

    if(heap->data == NULL)
    {
        free(heap);
        return NULL;
    }

    return heap;
}

//----------------------------------------heap insert----------------------------------------

static void t1_min_heap_insert(t1MinHeap *heap, t1DataReg reg, const argsOrd* args, int n) {

    if(heap->size >= heap->capacity) {

        heap->capacity *= 2;
        heap->data = (t1DataReg*)realloc(heap->data, (heap->capacity + 1) * sizeof(t1DataReg));
    }

    int i = ++(heap->size);
    heap->data[i] = reg;
    //Reorganiza a heap de baixo para cima.
    while(i > 1 && t1Ord(&heap->data[i], &heap->data[i/2], args, n) < 0) {

        t1DataReg aux = heap->data[i];
        heap->data[i] = heap->data[i/2];
        heap->data[i/2] = aux;

        i = i/2;
    }
}

static void t2_min_heap_insert(t2MinHeap *heap, t2DataReg reg, const argsOrd* args, int n) {

    if(heap->size >= heap->capacity) {

        heap->capacity *= 2;
        heap->data = (t2DataReg*)realloc(heap->data, (heap->capacity + 1) * sizeof(t2DataReg));
    }

    int i = ++(heap->size);
    heap->data[i] = reg;
    //Reorganiza a heap de baixo para cima.
    while(i > 1 && t2Ord(&heap->data[i], &heap->data[i/2], args, n) < 0) {

        t2DataReg aux = heap->data[i];
        heap->data[i] = heap->data[i/2];
        heap->data[i/2] = aux;

        i = i/2;
    }
}

//----------------------------------------heap extract----------------------------------------
static t1DataReg t1_min_heap_extract(t1MinHeap *heap, const argsOrd* args, int n) {

    t1DataReg smallest = heap->data[1];

    heap->data[1] = heap->data[heap->size];
    heap->size--;

    int i = 1;
    while (2 * i <= heap->size) {

        int leftBranch = 2 * i;
        int rightBranch = 2 * i + 1;
        int smallerBranch = leftBranch;

        if (rightBranch <= heap->size &&
            t1Ord(&heap->data[rightBranch], &heap->data[leftBranch], args, n) < 0) {

            smallerBranch = rightBranch;
        }

        if (t1Ord(&heap->data[i], &heap->data[smallerBranch], args, n) <= 0)
            break;

        t1DataReg temp = heap->data[i];
        heap->data[i] = heap->data[smallerBranch];
        heap->data[smallerBranch] = temp;

        i = smallerBranch;
    }

    return smallest;
}
static t2DataReg t2_min_heap_extract(t2MinHeap *heap, const argsOrd* args, int n) {

    t2DataReg smallest = heap->data[1];

    heap->data[1] = heap->data[heap->size];
    heap->size--;

    int i = 1;
    while (2 * i <= heap->size) {

        int leftBranch = 2 * i;
        int rightBranch = 2 * i + 1;
        int smallerBranch = leftBranch;

        if (rightBranch <= heap->size &&
            t2Ord(&heap->data[rightBranch], &heap->data[leftBranch], args, n) < 0) {

            smallerBranch = rightBranch;
        }

        if (t2Ord(&heap->data[i], &heap->data[smallerBranch], args, n) <= 0)
            break;

        t2DataReg temp = heap->data[i];
        heap->data[i] = heap->data[smallerBranch];
        heap->data[smallerBranch] = temp;

        i = smallerBranch;
    }

    return smallest;
}

//----------------------------------------File Ord----------------------------------------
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

    if(heap == NULL)
    {
        fclose(fEntrada);
        fclose(fSaida);
        return 0;
    }
    //Lê os registros e os insere na Heap.
    while (t1_data_read(&reg, fEntrada) != 0) {
        if (reg.removido == '0')
            t1_min_heap_insert(heap, reg, args, n);
    }
    fclose(fEntrada);

    t1HeaderReg outHeader = t1_header_init();
    t1_header_write(&outHeader, fSaida);

    //Extrai os registros e os escreve no arquivo de saída.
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

        if(heap == NULL)
    {
        fclose(fEntrada);
        fclose(fSaida);
        return 0;
    }
    //Lê os registros e os insere na Heap.
    while (t2_data_read(&reg, fEntrada) != 0) {
        if (reg.removido == '0') {
            t2_min_heap_insert(heap, reg, args, n);
        } else {
            t2_free_data_reg(&reg);
        }
    }
    fclose(fEntrada);

    t2HeaderReg outHeader = t2_header_init();
    t2_header_write(&outHeader, fSaida);
    
    //Extrai os registros e os escreve no arquivo de saída.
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