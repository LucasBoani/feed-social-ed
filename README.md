# Feed de Rede Social com Central de Notificações

**Disciplina:** Estrutura de Dados — Prova Prática 02
**Aluno:** *Lucas Viana Boani Paulucci*

## Estruturas de dados implementadas

|Parte da aplicação|ED|Por quê|
|-|-|-|
|Feed de postagens|**Lista duplamente encadeada** (`feed.h` / `feed.c`)|Permite rolar para baixo (posts antigos) e para cima (posts novos) em O(1), pois cada nó conhece o anterior e o próximo.|
|Central de notificações|**Pilha** encadeada (`notificacoes.h` / `notificacoes.c`)|LIFO: a interação mais recente é empilhada por último e aparece primeiro.|

Ambas usam **alocação dinâmica** (`malloc`/`free`) e ponteiros, sem limite fixo de tamanho.

## Aplicação prática

Simulação de uma rede social no terminal:

* O feed guarda os posts do mais novo (início) ao mais antigo (fim). Um **cursor** indica o post em exibição; o usuário **desce** (mais antigos) ou **sobe** (mais novos).
* Novos posts entram no **topo** do feed sem tirar o usuário de onde ele está.
* Interações (curtida, comentário, novo seguidor) geram notificações **empilhadas**; a mais recente é mostrada primeiro e pode ser "lida" (`pop`).

## Estrutura do projeto

```
main.c            # menu interativo (demonstração)
feed.h / feed.c   # lista duplamente encadeada (feed)
notificacoes.h / notificacoes.c   # pilha (notificações)
Makefile
```

### Operações principais

**Feed (lista dupla):** `feed\_criar`, `feed\_publicar` (insere no início), `feed\_descer`, `feed\_subir`, `feed\_ir\_para\_topo`, `feed\_atual` (consulta), `feed\_vazio`, `feed\_remover\_atual`, `feed\_destruir`.

**Notificações (pilha):** `notif\_criar`, `notif\_empilhar` (push), `notif\_desempilhar` (pop), `notif\_topo` (top), `notif\_vazia`, `notif\_destruir`.

## Como compilar e executar (Modalidade 1 — terminal)

Requer `gcc` (no Windows, use MinGW/MSYS2 ou WSL).

```bash
# com make
make
./feed\_social

# ou direto com gcc
gcc -std=c99 -Wall -Wextra -o feed\_social main.c feed.c notificacoes.c
./feed\_social          # Windows: feed\_social.exe
```

O programa já inicia com 5 posts e 3 notificações de exemplo. Use o menu numérico para navegar.

## Modalidade 2 (CPython) — opcional

O código C já compila como biblioteca dinâmica (`make lib` gera `libfeed.so`), pronta para ser carregada via `ctypes`. A interface web em Python ainda não foi implementada.

