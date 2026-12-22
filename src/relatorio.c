#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aluno.h"
#include "relatorio.h"

void gerarRelatorio(Aluno v[], int quantidade){
	float soma = 0;
	float mediaTotal;
	float maiorMedia = v[0].media;
	float menorMedia = v[0].media;
	int matMaior = v[0].matricula;
	int matMenor = v[0].matricula;

	int *contadores = (int *) calloc(3, sizeof(int));
	FILE *arquivo = fopen("data/relatorio.txt", "w");

	if(contadores == NULL || arquivo == NULL){
		printf("Erro ao gerar relatorio!\n");
	}else{
		for(int i = 0; i < quantidade; i++){
			soma += v[i].media;

			if(v[i].media > maiorMedia){
				maiorMedia = v[i].media;
				matMaior = v[i].matricula;
			}

			if(v[i].media < menorMedia){
				menorMedia = v[i].media;
				matMenor = v[i].matricula;
			}

			if(v[i].situacao == APROVADO){
				contadores[0]++;
			}else if(v[i].situacao == RECUPERACAO){
				contadores[1]++;
			}else{
				contadores[2]++;
			}
		}

		mediaTotal = soma / quantidade;
		float percentual = ((float) contadores[0] / quantidade) * 100;

		printf("Quantidade total de estudantes: %d\n", quantidade);
		printf("Media geral dos estudantes: %.2f\n", mediaTotal);
		printf("Maior media: %.2f (matricula %d)\n", maiorMedia, matMaior);
		printf("Menor media: %.2f (matricula %d)\n", menorMedia, matMenor);
		printf("Aprovados: %d\n", contadores[0]);
		printf("Em recuperacao: %d\n", contadores[1]);
		printf("Reprovados: %d\n", contadores[2]);
		printf("Percentual de aprovacao: %.2f%%\n", percentual);

		fprintf(arquivo, "Quantidade total de estudantes: %d\n", quantidade);
		fprintf(arquivo, "Media geral dos estudantes: %.2f\n", mediaTotal);
		fprintf(arquivo, "Maior media: %.2f (matricula %d)\n", maiorMedia, matMaior);
		fprintf(arquivo, "Menor media: %.2f (matricula %d)\n", menorMedia, matMenor);
		fprintf(arquivo, "Aprovados: %d\n", contadores[0]);
		fprintf(arquivo, "Em recuperacao: %d\n", contadores[1]);
		fprintf(arquivo, "Reprovados: %d\n", contadores[2]);
		fprintf(arquivo, "Percentual de aprovacao: %.2f%%\n", percentual);
	}

	if(contadores != NULL){
		free(contadores);
	}
	if(arquivo != NULL){
		fclose(arquivo);
	}
}