#pragma once
#include <string>
#include "tipos.h"

const char ARQUIVO_REGRAS[] = "regras.txt";
const char ARQUIVO_ESTATISTICAS[] = "estatisticas.dat";

// ---------- Arquivos texto ----------

// Le regras.txt: linhas "@CHAVE=VALOR" vao para 'cfg'; as demais formam o texto
// exibido ao jogador (devolvido em 'texto'). Retorna false e preenche 'erro' se falhar.
bool lerRegras(const std::string &caminho, Config &cfg, std::string &texto, std::string &erro);

// Le um arquivo texto simples (roteiro/regras de cada fase). Vazio se nao existir.
std::string lerTexto(const std::string &caminho);

std::string caminhoFase(int numeroFase);
std::string caminhoRegrasFase(int numeroFase);

// Carrega e valida a matriz de uma fase: dimensoes, caracteres permitidos,
// posicao inicial, existencia e alcance da saida, limites de inimigos.
// Em caso de erro 'fase' nao e alterada e 'erro' descreve o problema.
bool carregarFase(const std::string &caminho, Fase &fase, std::string &erro);

// ---------- Arquivo binario de estatisticas ----------

// Regra de comparacao de nomes: espacos no inicio/fim sao removidos, espacos
// repetidos viram um so e maiusculas/minusculas sao ignoradas.
void limparNome(const char *origem, char destino[TAM_NOME]);
bool nomesIguais(const char *a, const char *b);
bool nomeValido(const char *nome, std::string &erro);

bool garantirArquivoEstatisticas(const char *arquivo);
int buscarJogador(const char *arquivo, const char *nome, Estatistica &registro);
bool cadastrarJogador(const char *arquivo, const char *nome, Estatistica &registro);
bool atualizarEstatisticas(const char *arquivo, const char *nome, bool vitoria,
                           int pontos, int fasesConcluidas, Estatistica &atualizado);
int listarJogadores(const char *arquivo, Estatistica registros[], int maximo);
void ordenarRanking(Estatistica registros[], int quantidade);
void imprimirRegistros(const Estatistica registros[], int quantidade, const char *titulo);
