/**
 * @file main.c
 * @brief Feed de rede social com central de notificacoes (demonstracao via terminal).
 *
 * Feed         -> lista duplamente encadeada (feed.h / feed.c)
 * Notificacoes -> pilha encadeada            (notificacoes.h / notificacoes.c)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "feed.h"
#include "notificacoes.h"

/**
 * Le uma linha do teclado (sem o '\n').
 * @return 1 se leu, 0 se chegou ao fim da entrada (EOF).
 */
static int ler_linha(const char *prompt, char *buf, size_t n) {
    printf("%s", prompt);
    fflush(stdout);
    if (fgets(buf, (int)n, stdin) == NULL) {
        buf[0] = '\0';
        return 0;
    }
    buf[strcspn(buf, "\r\n")] = '\0';
    return 1;
}

/** Exibe o post sob o cursor, com a posicao e as direcoes possiveis. */
static void mostrar_post(const Feed *f) {
    printf("\n================ FEED ================\n");
    const Post *p = feed_atual(f);
    if (p == NULL) {
        printf("  (feed vazio - publique algo!)\n");
    } else {
        printf("  Post %d de %d   (id #%d)\n", feed_posicao(f), f->tamanho, p->id);
        printf("  @%s: %s\n", p->autor, p->texto);
        printf("  %s | %s\n",
               p->ant  ? "[subir: ha posts mais novos]" : "[topo do feed]",
               p->prox ? "[descer: ha posts mais antigos]" : "[fim do feed]");
    }
    printf("======================================\n");
}

/** Lista todas as notificacoes, da mais recente (topo) para a mais antiga. */
static void mostrar_notificacoes(const PilhaNotif *pilha) {
    printf("\n------ NOTIFICACOES (%d) ------\n", pilha->tamanho);
    if (notif_vazia(pilha)) {
        printf("  (nenhuma notificacao)\n");
    } else {
        int primeira = 1;
        for (const Notificacao *n = pilha->topo; n != NULL; n = n->abaixo) {
            printf("  %s #%d %s\n", primeira ? "-> NOVA:" : "        ", n->id, n->texto);
            primeira = 0;
        }
    }
    printf("-------------------------------\n");
}

/** Gera uma notificacao simulando a interacao de outro usuario com o post atual. */
static void simular_interacao(const Feed *f, PilhaNotif *pilha) {
    const Post *p = feed_atual(f);
    if (p == NULL) {
        printf("Nao ha post para interagir.\n");
        return;
    }

    char opcao[16], nome[MAX_AUTOR], texto[MAX_NOTIF_TEXTO];
    ler_linha("Interacao: 1) curtida  2) comentario  3) novo seguidor > ", opcao, sizeof opcao);
    ler_linha("Nome do usuario que interagiu > ", nome, sizeof nome);
    if (nome[0] == '\0') strcpy(nome, "alguem");

    switch (atoi(opcao)) {
    case 1:
        snprintf(texto, sizeof texto, "%s curtiu seu post #%d", nome, p->id);
        notif_empilhar(pilha, NOTIF_CURTIDA, texto);
        break;
    case 2:
        snprintf(texto, sizeof texto, "%s comentou no seu post #%d", nome, p->id);
        notif_empilhar(pilha, NOTIF_COMENTARIO, texto);
        break;
    case 3:
        snprintf(texto, sizeof texto, "%s comecou a seguir voce", nome);
        notif_empilhar(pilha, NOTIF_SEGUIDOR, texto);
        break;
    default:
        printf("Opcao invalida.\n");
        return;
    }
    printf("Notificacao recebida!\n");
}

/** Popula o feed e a pilha com dados de exemplo (para a demonstracao). */
static void carregar_exemplo(Feed *f, PilhaNotif *pilha) {
    /* Publicados do mais antigo para o mais novo. */
    feed_publicar(f, "ana",    "Primeiro dia de ferias, finalmente!");
    feed_publicar(f, "bruno",  "Alguem sabe resolver integral por partes?");
    feed_publicar(f, "carla",  "Entreguei o artigo, que alivio.");
    feed_publicar(f, "diego",  "Prova de Estrutura de Dados amanha. Fe!");
    feed_publicar(f, "eduarda","Listas encadeadas sao legais, sim.");
    feed_ir_para_topo(f);

    notif_empilhar(pilha, NOTIF_SEGUIDOR,   "bruno comecou a seguir voce");
    notif_empilhar(pilha, NOTIF_CURTIDA,    "ana curtiu seu post #2");
    notif_empilhar(pilha, NOTIF_COMENTARIO, "carla comentou no seu post #3");
}

static void menu(void) {
    printf("\n1) Descer (posts mais antigos)\n"
           "2) Subir (posts mais novos)\n"
           "3) Ir para o topo\n"
           "4) Publicar novo post\n"
           "5) Remover post atual\n"
           "6) Simular interacao no post atual\n"
           "7) Ver central de notificacoes\n"
           "8) Ler notificacao mais recente (desempilhar)\n"
           "0) Sair\n");
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    Feed *feed = feed_criar();
    PilhaNotif *notifs = notif_criar();
    if (feed == NULL || notifs == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente.\n");
        feed_destruir(feed);
        notif_destruir(notifs);
        return 1;
    }

    carregar_exemplo(feed, notifs);

    char entrada[16];
    int opcao = -1;
    while (opcao != 0) {
        mostrar_post(feed);
        const Notificacao *topo = notif_topo(notifs);
        if (topo != NULL) {
            printf("Voce tem %d notificacao(oes). Mais recente: %s\n", notifs->tamanho, topo->texto);
        }
        menu();
        if (!ler_linha("> ", entrada, sizeof entrada)) break; /* EOF */
        opcao = atoi(entrada);

        switch (opcao) {
        case 1:
            if (feed_descer(feed) == NULL) printf("Voce ja esta no fim do feed.\n");
            break;
        case 2:
            if (feed_subir(feed) == NULL) printf("Voce ja esta no topo do feed.\n");
            break;
        case 3:
            feed_ir_para_topo(feed);
            break;
        case 4: {
            char autor[MAX_AUTOR], texto[MAX_TEXTO];
            ler_linha("Autor > ", autor, sizeof autor);
            ler_linha("Texto (ate 140 caracteres) > ", texto, sizeof texto);
            if (autor[0] == '\0' || texto[0] == '\0') printf("Autor e texto sao obrigatorios.\n");
            else if (feed_publicar(feed, autor, texto) != NULL) printf("Post publicado no topo!\n");
            break;
        }
        case 5:
            if (feed_remover_atual(feed)) printf("Post removido.\n");
            else printf("Feed vazio.\n");
            break;
        case 6:
            simular_interacao(feed, notifs);
            break;
        case 7:
            mostrar_notificacoes(notifs);
            break;
        case 8: {
            Notificacao lida;
            if (notif_desempilhar(notifs, &lida)) printf("Lida: %s\n", lida.texto);
            else printf("Nenhuma notificacao para ler.\n");
            break;
        }
        case 0:
            break;
        default:
            printf("Opcao invalida.\n");
        }
    }

    feed_destruir(feed);
    notif_destruir(notifs);
    printf("Ate mais!\n");
    return 0;
}
