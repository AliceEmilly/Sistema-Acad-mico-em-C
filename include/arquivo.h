#ifndef ARQUIVO_H
#define ARQUIVO_H

int gravarDadosTxt(Aluno v[], int quantidade);
Aluno *carregarDadosTxt(Aluno v[], int *quantidade, int *capacidade);
int gravarDadosBin(Aluno v[], int quantidade);
Aluno *carregarDadosBin(Aluno v[], int *quantidade, int *capacidade);

#endif