#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "aluno.h"
#include "arquivo.h"

int gravarDadosTxt(Aluno v[], int quantidade){
	FILE *arquivo = fopen("data/alunos.txt", "w");

	if(arquivo == NULL){
		printf("Erro ao abrir arquivo!\n");
		return 1;
	}

	for(int i = 0; i < quantidade; i++){
		fprintf(arquivo, "\n");
		fprintf(arquivo,"Aluno: %d\n", i+1);
		fprintf(arquivo,"Matricula: %d\n", v[i].matricula);
		fprintf(arquivo,"Nome: %s\n", v[i].nome);
		fprintf(arquivo,"Curso: %s\n", v[i].curso);
		fprintf(arquivo,"Idade: %d\n", v[i].idade);
		fprintf(arquivo,"Nota 1: %.2f\n", v[i].nota1);
		fprintf(arquivo,"Nota 2: %.2f\n", v[i].nota2);
		fprintf(arquivo,"Media: %.2f\n", v[i].media);

		if(v[i].situacao == APROVADO){
			fputs("Situacao: Aprovado\n", arquivo);
		}else if(v[i].situacao == RECUPERACAO){
			fputs("Situacao: Recuperacao\n", arquivo);
		}else{
			fputs("Situacao: Reprovado\n", arquivo);
		}

	}
	
	fclose(arquivo);
	printf("Dados salvos com sucesso em data/alunos.txt (%d estudantes).\n", quantidade);
	return 0;
}

Aluno *carregarDadosTxt(Aluno v[], int *quantidade, int *capacidade){
    	FILE *arquivo = fopen("data/alunos.txt", "r");
    	int numero;
    	char situacao[20];

    	if(arquivo == NULL){
        	printf("Erro ao abrir arquivo!\n");
        	return v;
    	}

    	*quantidade = 0;

    	while(fscanf(arquivo, " Aluno: %d", &numero) == 1){

        	if(*quantidade == *capacidade){
            		Aluno *temp = realloc(v, *capacidade * 2 * sizeof(Aluno));
            		if(temp == NULL){
                		printf("Erro de memoria!\n");
                		fclose(arquivo);
                		return v;
            		}
            		v = temp;
            		*capacidade = *capacidade * 2;
        	}


		fscanf(arquivo, " Matricula: %d", &v[*quantidade].matricula);
		fscanf(arquivo, " Nome: %99[^\n]", v[*quantidade].nome);
		fscanf(arquivo, " Curso: %99[^\n]", v[*quantidade].curso);
		fscanf(arquivo, " Idade: %d", &v[*quantidade].idade);
		fscanf(arquivo, " Nota 1: %f", &v[*quantidade].nota1);
		fscanf(arquivo, " Nota 2: %f", &v[*quantidade].nota2);
		fscanf(arquivo, " Media: %f", &v[*quantidade].media);

        	if(strcmp(situacao, "Aprovado") == 0){
            		v[*quantidade].situacao = APROVADO;
        	}else if(strcmp(situacao, "Recuperacao") == 0){
            		v[*quantidade].situacao = RECUPERACAO;
        	}else{
            		v[*quantidade].situacao = REPROVADO;
        	}

        	(*quantidade)++;
    	}

    	fclose(arquivo);
	printf("%d estudante(s) carregado(s) de data/alunos.txt.\n", *quantidade);
    	return v;
}


int gravarDadosBin(Aluno v[], int quantidade){
    	FILE *arquivo = fopen("data/alunos.bin", "wb");

    	if(arquivo == NULL){
        	printf("Erro ao abrir arquivo!\n");
        	return 1;
    	}

    	fwrite(&quantidade, sizeof(int), 1, arquivo);

    	if(fwrite(v, sizeof(Aluno), quantidade, arquivo) != quantidade){
        	printf("Erro ao gravar os dados!\n");
        	fclose(arquivo);
        	return 1;
    	}

    	fclose(arquivo);
    	printf("Dados salvos com sucesso em data/alunos.bin (%d estudantes).\n", quantidade);
    	return 0;
}

Aluno *carregarDadosBin(Aluno v[], int *quantidade, int *capacidade){
    	FILE *arquivo = fopen("data/alunos.bin", "rb");
    	int total;

    	if(arquivo == NULL){
        	printf("Erro ao abrir arquivo!\n");
        	return v;
    	}

    	if(fread(&total, sizeof(int), 1, arquivo) != 1){
        	printf("Arquivo vazio ou corrompido!\n");
        	fclose(arquivo);
        	return v;
    	}

    	int novaCapacidade = *capacidade;
    	while(total > novaCapacidade){
        	novaCapacidade = novaCapacidade * 2;
    	}

    	if(novaCapacidade != *capacidade){
        	Aluno *temp = realloc(v, novaCapacidade * sizeof(Aluno));
        	if(temp == NULL){
            		printf("Erro de memoria!\n");
            		fclose(arquivo);
            		return v;
        	}
        	v = temp;
        	*capacidade = novaCapacidade;
    	}

    	*quantidade = fread(v, sizeof(Aluno), total, arquivo);

    	fclose(arquivo);
	printf("%d estudante(s) carregado(s) de data/alunos.bin.\n", *quantidade);
    	return v;
}