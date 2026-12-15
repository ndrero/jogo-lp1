# RoboLab: Desafio de Sobrevivência

Trabalho final de Linguagem de Programação I. Um robô explorador precisa
atravessar três setores de uma instalação invadida, evitando obstáculos e
robôs hostis, até alcançar a saída da terceira fase.

## Dependências

- Compilador C++17 (g++ ou clang++)
- [raylib](https://www.raylib.com/) 4.5 ou superior
  - macOS: `brew install raylib`
  - Linux (Debian/Ubuntu): `sudo apt install libraylib-dev` (ou compile a partir do código-fonte)
  - Windows: raylib instalada em `C:/raylib/raylib/src` (caminho usado no Makefile)

## Compilação e execução

```sh
make          # compila
make run      # compila e executa
make clean    # remove o executável
```

O jogo deve ser executado a partir da pasta do projeto, pois lê `regras.txt`,
`fases/` e `blocks/` por caminhos relativos.

## Controles

| Tecla | Ação |
|---|---|
| Setas ou W/A/S/D | Move o robô uma célula |
| ENTER / ESPAÇO | Avança telas (regras, início de fase, vida perdida, fim) |
| L | Na tela de estatísticas, alterna entre ranking e lista completa |
| N | Na tela de estatísticas, troca de jogador |
| ESC | Sai do jogo |

## Fluxo de execução

1. Lê `regras.txt` (texto e configuração) e valida as três fases.
2. Pede o nome do jogador: se já existir em `estatisticas.dat` é identificado,
   senão é cadastrado.
3. Cada fase mostra seu roteiro (`fases/regras_faseN.txt`) e é carregada de
   `fases/faseN.txt`.
4. O jogo roda na janela raylib (turnos: cada comando move o robô e depois os inimigos).
5. Ao fim da partida (vitória ou derrota) o resultado é gravado em `estatisticas.dat`.
6. São exibidos o registro do jogador, o ranking e a lista de jogadores
   (também impressos no terminal).

## Regras

- O robô começa com **3 corações** e **100 de energia**, na posição (linha 1, coluna 1).
- Não atravessa paredes nem sai da matriz.
- Energia igual a zero: se houver coração, um é gasto e a fase é reiniciada com energia cheia (corações são reservas de energia).
  Os pontos ganhos na fase são descartados (evita "farmar" coletáveis).
- Energia zerada sem corações: derrota. Chegar à saída da fase 3: vitória.
- Contato com inimigo = estar na mesma célula ou em uma célula vizinha (cima/baixo/esquerda/direita).

### Pontuação

| Evento | Pontos |
|---|---|
| Carvão | +1 |
| Diamante | +10 |
| Fase concluída | +50 |

### Configuração (`regras.txt`)

As linhas que começam com `@` no formato `@CHAVE=VALOR` são lidas como
configuração e não aparecem na tela de regras. Valores inválidos ou chaves
desconhecidas geram erro de carregamento.

| Chave | Padrão | Significado |
|---|---|---|
| `ENERGIA_MAX` | 100 | Energia inicial e máxima |
| `VIDAS_INICIAIS` | 3 | Vidas no início da partida |
| `DANO_CAMPO` / `RAIO_CAMPO` | 10 / 1 | Dano por turno dentro do raio de um campo elétrico |
| `DANO_FOGO` | 10 | Dano ao entrar no fogo (área de perigo) |
| `DANO_PATRULHEIRO` | 40 | Dano por contato com o patrulheiro |
| `DANO_PERSEGUIDOR` | 60 | Dano por contato com o perseguidor |
| `PONTOS_DIAMANTE`, `PONTOS_CARVAO`, `BONUS_FASE` | 10, 1, 50 | Pontuação |
| `DESLIZE_GELO` | 3 | Casas extras deslizadas no gelo |
| `TURNOS_TEIA` / `TEMPO_TEIA` | 2 / 8 | Comandos preso / segundos para a teia crescer de novo |
| `ALCANCE_SENTINELA`, `DANO_FLECHA`, `RECARGA_SENTINELA`, `VELOCIDADE_FLECHA` | 7, 25, 3, 2 | Sentinela |

## Arquivos de cenário (`fases/fase1.txt` … `fase3.txt`)

Matriz de **30 × 30**. São aceitos dois formatos:

- **Com separadores** (usado nos arquivos entregues): 30 números separados por espaço
  por linha. Necessário porque há códigos com dois dígitos (10–15).
- **Compacto** (sem separadores): 30 caracteres por linha, `0`–`9` e `A`–`F`
  para os códigos 10–15.

| Código | Elemento | Código | Elemento |
|---|---|---|---|
| 0 | Caminho livre | 7 | Início de patrulheiro (zumbi) |
| 1 | Parede fixa | 8 | Teia de aranha |
| 2 | Campo elétrico (esqueleto) | 9 | Início de perseguidor (creeper) |
| 3 | Estação de energia (cenoura) | 10 | Gelo |
| 4 | Saída (portal) | 11 | Diamante |
| 5 | Obstáculo especial: pérola do End | 12 | Carvão |
| 6 | Área de perigo: fogo | 13 | Sentinela |
| | | 14 | Porta (fechada) |
| | | 15 | Alavanca |

Os códigos 7 e 9 só marcam a posição inicial: ao carregar, a célula vira caminho
livre e a posição do inimigo passa a ser guardada em uma struct separada da matriz.

**Validações ao carregar** (erros aparecem na janela e no terminal):
número de linhas e de colunas, caracteres/códigos permitidos, posição inicial
(1,1) livre, existência de ao menos uma saída, saída alcançável a partir do
início (busca em largura) e limite de inimigos por fase.

## Obstáculos obrigatórios

| Obstáculo | Implementação |
|---|---|
| Parede fixa | Bloqueia robô, inimigos e flechas |
| Campo elétrico | Drena energia a cada turno na área 3×3 (vermelha) ao redor |
| Estação de energia | Recarga até `ENERGIA_MAX`; some após o uso |
| Robô patrulheiro | A cada turno escolhe ao acaso uma das direções livres, sem voltar pela célula de onde veio; só inverte a direção quando encontra um beco sem saída (bloqueio em todas as outras direções). Não atravessa paredes, a saída, outros inimigos nem o robô |
| Robô perseguidor | A cada turno dá um passo em direção ao robô pelo menor caminho (busca em largura), sem atravessar paredes |

## Obstáculos originais

| Nível | Obstáculo | Fase | Lógica |
|---|---|---|---|
| Básico | **Pérola do End** (5) | 1 (e 2, 3) | Regra simples da célula: ao entrar, o robô é teletransportado para o início da fase |
| Extra | **Porta e alavanca** (14, 15) | 3 | A porta bloqueia robô, inimigos e flechas. Ao pisar na alavanca, todas as portas da fase se abrem (a alavanca muda de lado). Ao reiniciar a fase elas fecham de novo. A validação exige uma alavanca quando há portas e confere se a saída é alcançável depois de abri-las |
| Básico (extra) | **Gelo** (10) | 2 | Ao entrar, o robô desliza mais `DESLIZE_GELO` casas na mesma direção, parando antes de paredes |
| Intermediário | **Teia** (8) | 2 | Depende de estado e tempo: prende o robô por `TURNOS_TEIA` comandos (os inimigos continuam se movendo). Ao se soltar, a teia se rompe e some; depois de `TEMPO_TEIA` segundos em tempo real ela volta a crescer (só se o robô não estiver em cima). A teia rompida aparece translúcida, com uma barra de regeneração |
| Avançado | **Sentinela** (13) | 3 | Combina detecção, deslocamento e interação. **Detecção:** observa sua linha e coluna até `ALCANCE_SENTINELA` casas, exigindo linha de visão livre (sem paredes no meio). **Deslocamento:** dispara uma flecha que avança `VELOCIDADE_FLECHA` casas por turno, verificando colisão a cada casa, e some ao bater em parede. **Interação:** a flecha que alcança o robô retira `DANO_FLECHA` de energia; após disparar, a sentinela espera `RECARGA_SENTINELA` turnos (olho laranja) e só tem uma flecha ativa por vez. A torre bloqueia a passagem |

Justificativa da dificuldade: a pérola e o gelo dependem só da célula atual;
a teia guarda estado no robô (`turnosPreso`) e no cenário (lista de teias
rompidas com o instante da ruptura); a sentinela mantém estado próprio
(recarga, direção, flecha ativa), faz verificação de linha de visão e simula
um projétil que se move e colide.

O fogo (6) funciona como a "área de perigo" do enunciado (retira energia ao entrar);
não é contado como obstáculo original, porque só muda o valor do dano.

## Estatísticas (`estatisticas.dat`)

Arquivo binário com um registro `struct Estatistica` (60 bytes) por jogador,
na ordem de cadastro. O arquivo é criado vazio se não existir.

- **Cadastrar:** ao digitar um nome novo, um registro zerado é adicionado ao final.
- **Buscar:** busca sequencial pelo nome.
- **Atualizar:** ao fim de cada partida o registro é lido, alterado e
  regravado no mesmo lugar (`seekp(indice * sizeof(Estatistica))`).
- **Listar:** tela de estatísticas (tecla L) e terminal.
- **Ranking:** ordenação por inserção pela maior pontuação (desempate: mais
  vitórias, depois menos partidas).

**Regra de comparação de nomes:** espaços no início e no fim são removidos,
espaços repetidos viram um só e maiúsculas/minúsculas são ignoradas. Assim
`"  Ana   Maria "` e `"ana maria"` são o mesmo jogador e não é possível
cadastrá-lo duas vezes. O nome deve ter de 2 a 39 caracteres ASCII imprimíveis
(a fonte padrão da raylib não exibe acentos).

**`fasesConcluidas`** soma as fases concluídas em todas as partidas.

**Partidas interrompidas:** se a janela for fechada (ESC ou botão fechar)
durante uma partida, ela é registrada como **derrota**, com a pontuação e as
fases concluídas até aquele momento. Fechar o jogo nas telas de regras, nome
ou estatísticas não altera o arquivo.

## Organização do código

| Arquivo | Conteúdo |
|---|---|
| `main.cpp` | Janela raylib e laço principal |
| `tipos.h` | Códigos das células, constantes e structs |
| `jogo.h/.cpp` | Estado do jogo, telas, turnos, progressão de fases e vidas |
| `robo.h/.cpp` | Movimentação do robô, gelo e dano |
| `obstaculos.h/.cpp` | Efeitos das células, campos, teia, patrulheiro, perseguidor, sentinela e colisões |
| `arquivos.h/.cpp` | Leitura de `regras.txt`, carregamento/validação das fases e arquivo binário |
| `desenho.h/.cpp` | Desenho do cenário, HUD e telas |
| `bfs.h/.cpp` | Busca em largura (perseguidor e validação de saída alcançável) |
