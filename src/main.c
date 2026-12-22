#include <stdio.h>
#include <stdlib.h>
#include "aluno.h"
#include "cadastro.h"
#include "relatorio.h"
#include "arquivo.h"

int main(void){
	int opcao = -1;
 	int capacidade = 5;
	int quantidade = 0;
	
	Aluno *listaEstudantes = (Aluno *) malloc(capacidade * sizeof(Aluno));

	if (listaEstudantes == NULL){
		printf("Erro na alocacao");
		return 1;
	}	

    	while(opcao != 0){
        	printf("=====================================\n");
       		printf("       SISTEMA DE GESTAO ACADEMICA\n");
       	 	printf("=====================================\n\n");

        	printf("1 - Cadastrar estudante\n");
        	printf("2 - Listar estudantes\n");
        	printf("3 - Buscar estudante por matricula\n");
        	printf("4 - Atualizar dados de estudante\n");
       	 	printf("5 - Remover estudante\n");
        	printf("6 - Salvar dados em arquivo texto\n");
        	printf("7 - Carregar dados de arquivo texto\n");
        	printf("8 - Salvar dados em arquivo binario\n");
        	printf("9 - Carregar dados de arquivo binario\n");
        	printf("10 - Gerar relatorio academico\n");
        	printf("0 - Encerrar programa\n\n");

        	printf("Escolha uma opcao: ");
        	scanf("%d", &opcao);
        	printf("\n");

        	switch(opcao){
           	 	case 1:
    				listaEstudantes = cadastrar(listaEstudantes, &quantidade, &capacidade);
    				break;

            		case 2:
                		if(quantidade == 0){
					printf("Nao ha estudantes cadastrados. Cadastre antes de listar.\n");
				}else{
					listar(listaEstudantes, quantidade);
				}
                
                		break;
            		case 3:
                		if(quantidade == 0){
					printf("Nao ha estudantes cadastrados. Cadastre antes de consultar.\n");
				}else{
					consultar(listaEstudantes, quantidade);
				}
                
                		break;
           		case 4:
				if(quantidade == 0){
					printf("Nao ha estudantes cadastrados. Cadastre antes de atualizar.\n");
				}else{
					atualizar(listaEstudantes, quantidade);
				}
               			
                		break;
            		case 5:
				if(quantidade == 0){
        					printf("Nao ha estudantes cadastrados. Cadastre antes de remover.\n");
    				}else{
        				remover(listaEstudantes, &quantidade);
    				}
    				break;
            		case 6:
                		if(quantidade == 0){
        				printf("Nao ha estudantes cadastrados. Cadastre antes de salvar.\n");
    				}else{
        				gravarDadosTxt(listaEstudantes, quantidade);
   	 			}
                
                		break;

            		case 7:
                		listaEstudantes = carregarDadosTxt(listaEstudantes, &quantidade, &capacidade);
                		break;

            		case 8:
                		if(quantidade == 0){
        				printf("Nao ha estudantes cadastrados. Cadastre antes de salvar.\n");
    				}else{
        				gravarDadosBin(listaEstudantes, quantidade);
   	 			}
    				break;

            		case 9:
                		listaEstudantes = carregarDadosBin(listaEstudantes, &quantidade, &capacidade);
                		break;

            		case 10:
				if(quantidade == 0){
					printf("Nao ha estudantes cadastrados. Cadastre antes de gerar relatorio.\n");
				}else{
					printf("-----------------Relatorio------------------\n");
					gerarRelatorio(listaEstudantes, quantidade);
                               		
				}
               			break;

           		case 0:
               			printf("Encerrando programa...\n");
                		break;

            		default:
                		printf("Opcao invalida. Tente novamente.\n");
        	}

        	printf("\n");
    }

	free(listaEstudantes);
	return 0;
}