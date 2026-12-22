#ifndef CADASTRO_H
#define CADASTRO_H

void verificarIdade(int *idade);
void verificarNotas(float *nota1, float *nota2);
Aluno* cadastrar(Aluno v[], int *quantidade, int *capacidade);
void listar(Aluno v[], int quantidade);
void consultar(Aluno v[], int quantidade);
void atualizar(Aluno v[], int quantidade);
void remover(Aluno v[], int *quantidade);

#endif