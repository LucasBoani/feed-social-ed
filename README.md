# Feed de Rede Social com Central de Notificações

**Disciplina:** Estrutura de Dados — Prova Prática 02
**Aluno:** Lucas Viana Boani Paulucci

## Estruturas de dados implementadas

| Parte da aplicação | ED | Por quê |
|---|---|---|
| Feed de postagens | **Lista duplamente encadeada** (`feed.h` / `feed.c`) | Permite rolar para baixo (posts antigos) e para cima (posts novos) em O(1), pois cada nó conhece o anterior e o próximo. |
| Central de notificações | **Pilha** encadeada (`notificacoes.h` / `notificacoes.c`) | LIFO: a interação mais recente é empilhada por último e aparece primeiro. |

Ambas usam **alocação dinâmica** (`malloc`/`free`) e ponteiros, sem limite fixo de tamanho.

## Aplicação prática

Simulação de uma rede social no terminal:

- O feed guarda os posts do mais novo (início) ao mais antigo (fim). Um **cursor** indica o post em exibição; o usuário **desce** (mais antigos) ou **sobe** (mais novos).
- Novos posts entram no **topo** do feed sem tirar o usuário de onde ele está.
- Interações (curtida, comentário, novo seguidor) geram notificações **empilhadas**; a mais recente é mostrada primeiro e pode ser "lida" (`pop`).

## Estrutura do projeto

```
main.c            # menu interativo no terminal (Modalidade 1)
feed.h / feed.c   # lista duplamente encadeada (feed)
notificacoes.h / notificacoes.c   # pilha (notificações)
app.py            # interface web: Flask + ctypes (Modalidade 2)
templates/index.html   # página da interface web
requirements.txt  # dependências Python (flask)
Makefile
```

### Operações principais

**Feed (lista dupla):** `feed_criar`, `feed_publicar` (insere no início), `feed_descer`, `feed_subir`, `feed_ir_para_topo`, `feed_atual` (consulta), `feed_vazio`, `feed_remover_atual`, `feed_destruir`.

**Notificações (pilha):** `notif_criar`, `notif_empilhar` (push), `notif_desempilhar` (pop), `notif_topo` (top), `notif_vazia`, `notif_destruir`.

## Como compilar e executar (Modalidade 1 — terminal)

Requer `gcc` (no Windows, use MinGW/MSYS2 ou WSL).

```bash
# com make
make
./feed_social

# ou direto com gcc
gcc -std=c99 -Wall -Wextra -o feed_social main.c feed.c notificacoes.c
./feed_social          # Windows: feed_social.exe
```

O programa já inicia com 5 posts e 3 notificações de exemplo. Use o menu numérico para navegar.

## Modalidade 2 — Interface web com CPython (desafio extra)

O mesmo código em C (`feed.c` e `notificacoes.c`) é compilado como **biblioteca dinâmica** (`libfeed.so`) e carregado pelo Python com `ctypes`. A interface web usa **Flask**. O estado (lista e pilha) fica na memória do C: o Python não guarda cópia, apenas chama as funções e lê as structs seguindo os ponteiros `ant`, `prox` e `abaixo`. A página mostra o cursor do feed, os ponteiros de cada post, a pilha de notificações e um log com a função C chamada em cada clique.

Requer `gcc`, `make` e Python 3.

```bash
make lib                      # gera libfeed.so
pip install -r requirements.txt   # instala o Flask
python3 app.py                # sobe o servidor
```

Depois abra **http://localhost:5000** no navegador. No GitHub Codespaces, clique em "Abrir no navegador" quando aparecer o aviso da porta 5000 (ou use a aba **Portas**).

No Windows, compile a biblioteca com `gcc -shared -o libfeed.dll feed.c notificacoes.c` e rode `python app.py`.
