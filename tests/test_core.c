#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "camp.h"
#include "corridas.h"
#include "historico.h"
#include "itens.h"
#include "oficina.h"
#include "pilotos.h"
#include "simulacao.h"

static int check_avl(Camp *root)
{
    if (!root) return 0;
    int a = check_avl(root->esq), b = check_avl(root->dir);
    assert(abs(a-b) <= 1);
    assert(root->alt == 1 + (a > b ? a : b));
    if (root->esq) assert(root->esq->pontos <= root->pontos);
    if (root->dir) assert(root->dir->pontos >= root->pontos);
    return root->alt;
}

int main(void)
{
    srand(42);
    Camp *tree = NULL;
    char names[30][50];
    for (int i=0;i<30;i++) {
        snprintf(names[i], sizeof names[i], "Piloto %d", i);
        tree = inserir(tree,names[i],i%4);
        check_avl(tree);
    }
    tree = att_pont(tree,names[11],20);
    assert(search(tree,names[11])->pontos == 23);
    check_avl(tree);
    for(int i=0;i<30;i++) {
        int points=search(tree,names[i])->pontos;
        tree=remover(tree,points,names[i]);
        assert(!search(tree,names[i]));
        check_avl(tree);
    }
    assert(!tree);
    Corrida *tracks = cria_pistas();
    assert(tracks);
    HeapCorridas heap;
    iniciar_heap(&heap, tracks);
    free(tracks);
    Itens *catalog = inicializar_itens();
    assert(catalog);
    int totals[7];
    for (int i=0;i<7;i++) totals[i]=catalog[i].quanti;
    distribuir_itens_pistas(&heap,catalog);
    for (int i=0;i<7;i++) {
        int sum = catalog[i].quanti;
        for (int j=0;j<5;j++) sum += heap.corridas[j].itens[i];
        assert(sum == totals[i]);
    }
    int prev=100;
    while(heap.tamanho) {
        Corrida c=remover_corrida(&heap);
        assert(c.perigo<=prev); prev=c.perigo;
        devolver(catalog,&c);
    }
    for(int i=0;i<7;i++) assert(catalog[i].quanti==totals[i]);
    NoPiloto *list=inicializar_pilotos_padrao();
    assert(list && list->proximo && list->proximo->anterior==list);
    NoPiloto *participants[3]={list,list->proximo,list->proximo->proximo};
    ResultadoPiloto ranking[3];
    Corrida c={.perigo=30,.clima=1,.voltas=3};
    participants[0]->piloto.item=2;
    simular_corrida(&c,participants,3,catalog,ranking);
    assert(participants[0]->piloto.item==-1);
    assert(ranking[0].resultado>=ranking[1].resultado && ranking[1].resultado>=ranking[2].resultado);
    Oficina shop={0};
    put_kart(&shop.damaged,list->piloto.kart,list->piloto.nome);
    put_kart(&shop.damaged,list->proximo->piloto.kart,list->proximo->piloto.nome);
    repair_damaged(&shop.damaged,list);
    assert(shop.damaged.tam==1 && !strcmp(shop.damaged.inicio->piloto,list->proximo->piloto.nome));
    liberar_oficina(&shop.damaged);
    put_destroyed(&shop.destruct,list->piloto.kart,list->piloto.nome);
    repair_destructed(&shop.destruct,list);
    assert(shop.destruct.tam==0);
    Historico *hist=NULL;
    Piloto positions[2]={list->piloto,list->proximo->piloto};
    hist=registro_fim(hist,c,1,positions,2);
    assert(hist && hist->num_pilots==2);
    listar_vencedores(hist);
    liberar_historico(hist);
    hist = NULL;
    for (int i=0;i<60;i++) {
        snprintf(positions[0].nome,sizeof positions[0].nome,"Piloto %d",i);
        snprintf(positions[1].nome,sizeof positions[1].nome,"Oponente %d",i);
        hist=registro_fim(hist,c,1,positions,2);
    }
    rivals(hist);
    liberar_historico(hist);
    liberar_lista_pilotos(list);
    free(catalog);
    puts("AVL, heap, estoque, corrida, oficina e histórico: OK");
    return 0;
}
