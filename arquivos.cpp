#include "arquivos.h"
#include "bfs.h"
#include <cctype>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;


static string semEspacosNasPontas(const string &s){
    size_t ini = s.find_first_not_of(" \t\r\n");
    if(ini == string::npos) return "";
    size_t fim = s.find_last_not_of(" \t\r\n");
    return s.substr(ini, fim - ini + 1);
}

static bool converterInteiro(const string &s, int &valor){
    if(s.empty()) return false;
    for(char c : s) if(!isdigit((unsigned char)c)) return false;
    if(s.size() > 6) return false;
    valor = stoi(s);
    return true;
}

bool lerRegras(const string &caminho, Config &cfg, string &texto, string &erro){
    ifstream arquivo(caminho);
    if(!arquivo.is_open()){
        erro = "Nao foi possivel abrir " + caminho;
        return false;
    }

    struct Chave { const char *nome; int *valor; int minimo; };
    Chave chaves[] = {
        {"ENERGIA_MAX", &cfg.energiaMax, 1},
        {"VIDAS_INICIAIS", &cfg.vidasIniciais, 1},
        {"DANO_CAMPO", &cfg.danoCampo, 0},
        {"RAIO_CAMPO", &cfg.raioCampo, 0},
        {"DANO_FOGO", &cfg.danoFogo, 0},
        {"DANO_PATRULHEIRO", &cfg.danoPatrulheiro, 0},
        {"DANO_PERSEGUIDOR", &cfg.danoPerseguidor, 0},
        {"PONTOS_DIAMANTE", &cfg.pontosDiamante, 0},
        {"PONTOS_CARVAO", &cfg.pontosCarvao, 0},
        {"BONUS_FASE", &cfg.bonusFase, 0},
        {"DESLIZE_GELO", &cfg.deslizeGelo, 0},
        {"TURNOS_TEIA", &cfg.turnosTeia, 1},
        {"TEMPO_TEIA", &cfg.tempoTeia, 1},
        {"ALCANCE_SENTINELA", &cfg.alcanceSentinela, 1},
        {"DANO_FLECHA", &cfg.danoFlecha, 0},
        {"RECARGA_SENTINELA", &cfg.recargaSentinela, 0},
        {"VELOCIDADE_FLECHA", &cfg.velocidadeFlecha, 1},
    };
    const int numChaves = sizeof(chaves) / sizeof(chaves[0]);

    texto.clear();
    string linha;
    int numeroLinha = 0;
    while(getline(arquivo, linha)){
        numeroLinha++;
        if(!linha.empty() && linha.back() == '\r') linha.pop_back();

        if(linha.empty() || linha[0] != '@'){
            texto += linha + "\n";
            continue;
        }

        // Linha de configuracao: @CHAVE=VALOR
        size_t igual = linha.find('=');
        string chave = semEspacosNasPontas(linha.substr(1, igual == string::npos ? string::npos : igual - 1));
        string valorTexto = igual == string::npos ? "" : semEspacosNasPontas(linha.substr(igual + 1));

        bool encontrada = false;
        for(int k = 0; k < numChaves; k++){
            if(chave != chaves[k].nome) continue;
            encontrada = true;
            int valor;
            if(!converterInteiro(valorTexto, valor) || valor < chaves[k].minimo){
                erro = caminho + " linha " + to_string(numeroLinha) + ": valor invalido para " + chave;
                return false;
            }
            *chaves[k].valor = valor;
        }
        if(!encontrada){
            erro = caminho + " linha " + to_string(numeroLinha) + ": chave desconhecida '" + chave + "'";
            return false;
        }
    }
    return true;
}

string lerTexto(const string &caminho){
    ifstream arquivo(caminho);
    string texto, linha;
    while(getline(arquivo, linha)){
        if(!linha.empty() && linha.back() == '\r') linha.pop_back();
        texto += linha + "\n";
    }
    return texto;
}

string caminhoFase(int numeroFase){
    return "fases/fase" + to_string(numeroFase) + ".txt";
}

string caminhoRegrasFase(int numeroFase){
    return "fases/regras_fase" + to_string(numeroFase) + ".txt";
}

// Converte um codigo do arquivo: numero decimal ("13") ou, no formato
// compacto, um caractere '0'-'9' / 'A'-'F' (10 a 15).
static bool converterCodigo(const string &token, int &codigo){
    if(token.size() == 1 && isalpha((unsigned char)token[0])){
        codigo = 10 + (toupper((unsigned char)token[0]) - 'A');
    } else if(!converterInteiro(token, codigo)){
        return false;
    }
    return codigo >= 0 && codigo <= MAIOR_CODIGO_ARQUIVO;
}

static bool lerLinhaDaMatriz(const string &linha, int numeroLinha, int codigos[COLUNAS], string &erro){
    string tokens[COLUNAS + 1];
    int quantidade = 0;

    if(linha.find_first_of(" \t") != string::npos){
        istringstream fluxo(linha);
        string token;
        while(fluxo >> token){
            if(quantidade <= COLUNAS) tokens[quantidade] = token;
            quantidade++;
        }
    } else {
        for(char c : linha){
            if(quantidade <= COLUNAS) tokens[quantidade] = string(1, c);
            quantidade++;
        }
    }

    if(quantidade != COLUNAS){
        erro = "linha " + to_string(numeroLinha) + " tem " + to_string(quantidade) +
               " colunas (esperado " + to_string(COLUNAS) + ")";
        return false;
    }
    for(int j = 0; j < COLUNAS; j++){
        if(!converterCodigo(tokens[j], codigos[j])){
            erro = "linha " + to_string(numeroLinha) + ", coluna " + to_string(j + 1) +
                   ": codigo invalido '" + tokens[j] + "'";
            return false;
        }
    }
    return true;
}

bool carregarFase(const string &caminho, Fase &destino, string &erro){
    ifstream arquivo(caminho);
    if(!arquivo.is_open()){
        erro = "Nao foi possivel abrir " + caminho;
        return false;
    }

    static Fase fase;
    fase.numCampos = fase.numPatrulheiros = fase.numPerseguidores = 0;
    fase.numSentinelas = fase.numTeiasRompidas = 0;

    string linha;
    int numeroLinha = 0;
    int linhasLidas = 0;
    bool fimDaMatriz = false;
    while(getline(arquivo, linha)){
        numeroLinha++;
        if(!linha.empty() && linha.back() == '\r') linha.pop_back();
        if(semEspacosNasPontas(linha).empty()){
            fimDaMatriz = linhasLidas > 0;  // linhas vazias so sao aceitas no final
            continue;
        }
        if(fimDaMatriz || linhasLidas >= LINHAS){
            erro = caminho + ": mais de " + to_string(LINHAS) + " linhas na matriz";
            return false;
        }
        string erroLinha;
        if(!lerLinhaDaMatriz(linha, numeroLinha, fase.mapa[linhasLidas], erroLinha)){
            erro = caminho + ": " + erroLinha;
            return false;
        }
        linhasLidas++;
    }
    if(linhasLidas != LINHAS){
        erro = caminho + ": " + to_string(linhasLidas) + " linhas (esperado " + to_string(LINHAS) + ")";
        return false;
    }


    if(fase.mapa[LINHA_INICIAL][COLUNA_INICIAL] != GRAMA){
        erro = caminho + ": a posicao inicial (" + to_string(LINHA_INICIAL) + "," +
               to_string(COLUNA_INICIAL) + ") precisa ser caminho livre (0)";
        return false;
    }

    int numSaidas = 0, numPortas = 0, numAlavancas = 0;
    for(int i = 0; i < LINHAS; i++){
        for(int j = 0; j < COLUNAS; j++){
            int tipo = fase.mapa[i][j];
            if(tipo == SAIDA) numSaidas++;
            if(tipo == PORTA) numPortas++;
            if(tipo == ALAVANCA) numAlavancas++;

            if(tipo == CAMPO){
                if(fase.numCampos == MAX_CAMPOS){ erro = caminho + ": campos eletricos demais"; return false; }
                fase.campos[fase.numCampos++] = {i, j};
            } else if(tipo == PATRULHEIRO){
                if(fase.numPatrulheiros == MAX_PATRULHEIROS){ erro = caminho + ": patrulheiros demais"; return false; }
                fase.patrulheiros[fase.numPatrulheiros++] = {i, j, 0, 0};
                fase.mapa[i][j] = GRAMA;
            } else if(tipo == PERSEGUIDOR){
                if(fase.numPerseguidores == MAX_PERSEGUIDORES){ erro = caminho + ": perseguidores demais"; return false; }
                fase.perseguidores[fase.numPerseguidores++] = {i, j};
                fase.mapa[i][j] = GRAMA;
            } else if(tipo == SENTINELA){
                if(fase.numSentinelas == MAX_SENTINELAS){ erro = caminho + ": sentinelas demais"; return false; }
                fase.sentinelas[fase.numSentinelas++] = {i, j, 0, 0, 1, {0, 0, 0, 0, false}};
            }
        }
    }

    if(numSaidas == 0){
        erro = caminho + ": a fase nao possui saida (4)";
        return false;
    }
    if(numPortas > 0 && numAlavancas == 0){
        erro = caminho + ": ha portas (14) mas nenhuma alavanca (15)";
        return false;
    }
    Posicao inicio = {LINHA_INICIAL, COLUNA_INICIAL};
    bool saidaAlcancavel = existeCaminhoAte(fase.mapa, inicio, SAIDA);
    if(!saidaAlcancavel && existeCaminhoAte(fase.mapa, inicio, ALAVANCA)){
        // Testa de novo como se a alavanca ja tivesse aberto as portas
        static int mapaAberto[LINHAS][COLUNAS];
        for(int i = 0; i < LINHAS; i++)
            for(int j = 0; j < COLUNAS; j++)
                mapaAberto[i][j] = fase.mapa[i][j] == PORTA ? PORTA_ABERTA : fase.mapa[i][j];
        saidaAlcancavel = existeCaminhoAte(mapaAberto, inicio, SAIDA);
    }
    if(!saidaAlcancavel){
        erro = caminho + ": a saida nao e alcancavel a partir da posicao inicial";
        return false;
    }

    destino = fase;
    return true;
}


void limparNome(const char *origem, char destino[TAM_NOME]){
    int n = 0;
    bool espacoPendente = false;
    for(int i = 0; origem[i] != '\0' && n < TAM_NOME - 1; i++){
        if(isspace((unsigned char)origem[i])){
            espacoPendente = n > 0;
            continue;
        }
        if(espacoPendente && n < TAM_NOME - 2) destino[n++] = ' ';
        espacoPendente = false;
        destino[n++] = origem[i];
    }
    destino[n] = '\0';
}

bool nomesIguais(const char *a, const char *b){
    char limpoA[TAM_NOME], limpoB[TAM_NOME];
    limparNome(a, limpoA);
    limparNome(b, limpoB);
    for(int i = 0; ; i++){
        if(tolower((unsigned char)limpoA[i]) != tolower((unsigned char)limpoB[i])) return false;
        if(limpoA[i] == '\0') return true;
    }
}

bool nomeValido(const char *nome, string &erro){
    char limpo[TAM_NOME];
    limparNome(nome, limpo);
    if(strlen(limpo) < 2){
        erro = "O nome precisa ter pelo menos 2 caracteres";
        return false;
    }
    for(int i = 0; limpo[i] != '\0'; i++){
        unsigned char c = limpo[i];
        if(c < 32 || c > 126){
            erro = "Use apenas letras sem acento, numeros e simbolos simples";
            return false;
        }
    }
    return true;
}

bool garantirArquivoEstatisticas(const char *arquivo){
    ifstream teste(arquivo, ios::binary);
    if(teste.is_open()) return true;
    ofstream novo(arquivo, ios::binary);
    return novo.is_open();
}

int buscarJogador(const char *arquivo, const char *nome, Estatistica &registro){
    ifstream entrada(arquivo, ios::binary);
    if(!entrada.is_open()) return -1;

    Estatistica atual;
    int indice = 0;
    while(entrada.read(reinterpret_cast<char *>(&atual), sizeof(Estatistica))){
        if(nomesIguais(atual.nome, nome)){
            registro = atual;
            return indice;
        }
        indice++;
    }
    return -1;
}

bool cadastrarJogador(const char *arquivo, const char *nome, Estatistica &registro){
    Estatistica existente;
    if(buscarJogador(arquivo, nome, existente) != -1) return false;

    Estatistica novo = {};
    limparNome(nome, novo.nome);

    ofstream saida(arquivo, ios::binary | ios::app);
    if(!saida.is_open()) return false;
    saida.write(reinterpret_cast<const char *>(&novo), sizeof(Estatistica));
    if(!saida) return false;

    registro = novo;
    return true;
}

bool atualizarEstatisticas(const char *arquivo, const char *nome, bool vitoria,
                           int pontos, int fasesConcluidas, Estatistica &atualizado){
    Estatistica registro;
    int indice = buscarJogador(arquivo, nome, registro);
    if(indice == -1){
        if(!cadastrarJogador(arquivo, nome, registro)) return false;
        indice = buscarJogador(arquivo, nome, registro);
    }

    registro.partidasJogadas++;
    if(vitoria) registro.vitorias++;
    else registro.derrotas++;
    if(pontos > registro.maiorPontuacao) registro.maiorPontuacao = pontos;
    registro.fasesConcluidas += fasesConcluidas;

    fstream arq(arquivo, ios::binary | ios::in | ios::out);
    if(!arq.is_open()) return false;
    arq.seekp((streamoff)indice * sizeof(Estatistica), ios::beg);
    arq.write(reinterpret_cast<const char *>(&registro), sizeof(Estatistica));
    if(!arq) return false;

    atualizado = registro;
    return true;
}

int listarJogadores(const char *arquivo, Estatistica registros[], int maximo){
    ifstream entrada(arquivo, ios::binary);
    if(!entrada.is_open()) return 0;
    int quantidade = 0;
    while(quantidade < maximo &&
          entrada.read(reinterpret_cast<char *>(&registros[quantidade]), sizeof(Estatistica))){
        quantidade++;
    }
    return quantidade;
}

// Ordenacao por insercao: maior pontuacao, depois mais vitorias, depois menos partidas.
static bool vemAntes(const Estatistica &a, const Estatistica &b){
    if(a.maiorPontuacao != b.maiorPontuacao) return a.maiorPontuacao > b.maiorPontuacao;
    if(a.vitorias != b.vitorias) return a.vitorias > b.vitorias;
    return a.partidasJogadas < b.partidasJogadas;
}

void ordenarRanking(Estatistica registros[], int quantidade){
    for(int i = 1; i < quantidade; i++){
        Estatistica chave = registros[i];
        int j = i - 1;
        while(j >= 0 && vemAntes(chave, registros[j])){
            registros[j + 1] = registros[j];
            j--;
        }
        registros[j + 1] = chave;
    }
}

void imprimirRegistros(const Estatistica registros[], int quantidade, const char *titulo){
    cout << "\n=== " << titulo << " ===\n";
    cout << left << setw(4) << "#" << setw(TAM_NOME) << "Nome" << right
         << setw(9) << "Partidas" << setw(9) << "Vitorias" << setw(9) << "Derrotas"
         << setw(9) << "Recorde" << setw(8) << "Fases" << "\n";
    for(int i = 0; i < quantidade; i++){
        const Estatistica &e = registros[i];
        cout << left << setw(4) << i + 1 << setw(TAM_NOME) << e.nome << right
             << setw(9) << e.partidasJogadas << setw(9) << e.vitorias << setw(9) << e.derrotas
             << setw(9) << e.maiorPontuacao << setw(8) << e.fasesConcluidas << "\n";
    }
    if(quantidade == 0) cout << "(nenhum jogador cadastrado)\n";
}
