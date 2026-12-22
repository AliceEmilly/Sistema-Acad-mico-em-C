#include <stdio.h>
#include <stdlib.h>
#include "aluno.h"

void verificarIdade(int *idade){
    do{
        printf("Digite a idade: ");
        scanf("%d", idade);   
	
	if(*idade <= 0 || *idade > 120){
		printf("Idade invalida. Digite novamente\n");
	}

    }while(*idade <= 0 || *idade > 120);
}

void verificarNotas(float *nota1, float *nota2){
	do{
		printf("Digite a primeira nota: ");
		scanf("%f", nota1);
		printf("\n");

		printf("Digite a segunda nota: ");
		scanf("%f", nota2);
		printf("\n");
			
		if((*nota1 > 10.0 || *nota1 < 0.0) || (*nota2 > 10.0 ||  *nota2 < 0.0)){
			printf("As notas precisam esta entre o intervalo de 0 a 10. Digite novamente.\n");
		}

	}while((*nota1 > 10.0 ||  *nota1 < 0.0) || (*nota2 > 10.0 ||  *nota2 < 0.0));
}

Aluno *cadastrar(Aluno v[], int *quantidade, int *capacidade){
	int testeM;
	float media;
	int qtd, verificacaoMatricula;

	printf("Quantos alunos voce deseja cadastrar: ");
	scanf("%d", &qtd);

    	int novaCapacidade = *capacidade;
    	while(*quantidade + qtd > novaCapacidade){
        	novaCapacidade = novaCapacidade * 2;
    	}

    	if(novaCapacidade != *capacidade){
        	Aluno *temp = realloc(v, novaCapacidade * sizeof(Aluno));

        	if(temp == NULL){
            		printf("Erro de memoria!\n");
            		return v;
        	}

        	v = temp;
       		*capacidade = novaCapacidade;
    	}

	for(int i = 0; i < qtd; i++){
		int pos = *quantidade;
		printf("\n");
		printf("Aluno %d\n", i + 1);

		do{
   	 		testeM = 0;
    			printf("Digite a matricula: ");
    			scanf("%d", &verificacaoMatricula);

    			if(verificacaoMatricula == 0){
        			printf("Matricula precisa ser diferente de 0. Digite outra.\n");
        			testeM++;
    			}else{
        			for(int j = 0; j < *quantidade; j++){
            				if(verificacaoMatricula == v[j].matricula){
               	 				printf("Matricula ja existe. Digite outra.\n");
                				testeM++;
                				break;
            				}
        			}
    			}
		}while(testeM != 0);

		v[pos].matricula = verificacaoMatricula;
		printf("\n");

		printf("Digite o nome do aluno: ");
		scanf(" %99[^\n]", v[pos].nome);
		printf("\n");

		printf("Digite o curso: ");
		scanf(" %99[^\n]", v[pos].curso);
		printf("\n");
	
		verificarIdade(&v[pos].idade);
		printf("\n");

		verificarNotas(&v[pos].nota1, &v[pos].nota2);
		printf("\n");

		media = (v[pos].nota1+v[pos].nota2)/2;
		v[pos].media = media;

		if(media>=7.0){
			v[pos].situacao = APROVADO;
		}else if (media>= 5.0 && media<7.0){
			v[pos].situacao = RECUPERACAO;
		}else{
			v[pos].situacao = REPROVADO;
		}
		
		(*quantidade)++;
	}

	printf("Cadastro feito com sucesso!!\n");
	return v;
}

void listar(Aluno v[], int quantidade){
	for(int i = 0; i < quantidade; i++){
		printf("Aluno: %d\n", i+1);
		printf("Matricula: %d\n", v[i].matricula);
		printf("Nome: %s\n", v[i].nome);
		printf("Curso: %s\n", v[i].curso);
		printf("Idade: %d\n", v[i].idade);
		printf("Nota 1: %.2f\n", v[i].nota1);
		printf("Nota 2: %.2f\n", v[i].nota2);
		printf("Media: %.2f\n", v[i].media);
			
		if(v[i].situacao == APROVADO){
			printf("Situacao: Aprovado\n");

		}else if(v[i].situacao == RECUPERACAO){
			printf("Situacao: Recuperacao\n");
		
		}else{
			printf("Situacao: Reprovado\n");
		}
		
		printf("\n");

	}

}

void consultar(Aluno v[], int quantidade){
	int matriculaAluno;
	int mExistente = 0;
	
	printf("Digite a matricula do aluno que voce deseja consultar: ");
	scanf("%d", &matriculaAluno);

	for(int i = 0; i < quantidade; i++){
		if(matriculaAluno == v[i].matricula){
			printf("Nome: %s\n", v[i].nome);
			printf("Curso: %s\n", v[i].curso);
			printf("Idade: %d\n", v[i].idade);
			printf("Nota 1: %.2f\n", v[i].nota1);
			printf("Nota 2: %.2f\n", v[i].nota2);
			printf("Media: %.2f\n", v[i].media);
			
			if(v[i].situacao == APROVADO){
				printf("Situacao: Aprovado\n");

			}else if(v[i].situacao == RECUPERACAO){
				printf("Situacao: Recuperacao\n");
		
			}else{
				printf("Situacao: Reprovado\n");
			}
			
			mExistente++;
		}
	}

	if(mExistente == 0){
		printf("Essa matricula nao existe no sistema. Registre ou digite a matricula correta.");
		printf("\n");
	}

}

void atualizar(Aluno v[], int quantidade){
	int matriculaAluno;
	int mExistente = 0;
	float novaMedia;

	printf("Digite a matricula do aluno que voce deseja atualizar os dados: ");
	scanf("%d", &matriculaAluno);

	for(int i = 0; i < quantidade; i++){
		if(matriculaAluno == v[i].matricula){
			
			printf("Digite o nome: ");
			scanf(" %99[^\n]", v[i].nome);
			printf("\n");

			printf("Digite o curso: ");
			scanf(" %99[^\n]", v[i].curso);
			printf("\n");

			verificarIdade(&v[i].idade);
			printf("\n");

			verificarNotas(&v[i].nota1, &v[i].nota2);
			printf("\n");

			novaMedia = (v[i].nota1+v[i].nota2)/2;
			v[i].media = novaMedia;

			if(novaMedia>=7.0){
				v[i].situacao = APROVADO;
			}else if (novaMedia>= 5.0 && novaMedia<7.0){
				v[i].situacao = RECUPERACAO;
			}else{
				v[i].situacao = REPROVADO;
			}
		
			printf("\n");
			
			printf("Atualizacao feita com sucesso.");
			mExistente++;
		}
	}

	if(mExistente == 0){
		printf("Essa matricula nao existe no sistema. Registre ou digite a matricula correta.");
		printf("\n");
	}
	printf("\n");

}

void remover(Aluno v[], int *quantidade){
    	int matriculaAluno, pos = -1;

    	printf("Digite a matricula o aluno que deseja remover: ");
    	scanf("%d", &matriculaAluno);

    	for(int i = 0; i < *quantidade && pos == -1; i++){
        	if(v[i].matricula == matriculaAluno){
            		pos = i;
        	}
    	}

    	if(pos == -1){
        	printf("Essa matricula nao existe no sistema. Registre ou digite a matricula correta.");
		printf("\n");
    	}else{
        	for(int j = pos; j < *quantidade - 1; j++){
            		v[j] = v[j + 1];
        	}

        	(*quantidade)--;
        	printf("Aluno removido com sucesso.\n");
    	}
}
