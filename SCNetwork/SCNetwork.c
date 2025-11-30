#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h> // medir o tempo de execucao
#include <locale.h>

#define CSV_LINHA_MAX_COMPRIMENTO 1024
#define GRAFO_MAX_ESTACOES 100
#define NUM_ROTAS_BLOQUEADAS 4

// aresta
typedef struct GrafoAresta {
	int destino_id;
	int peso_risco;
	struct GrafoAresta *prox;
} GrafoAresta;

// vertice
typedef struct {
	char nome[20];
	GrafoAresta *head_arestas;
} GrafoVertice;

// dados da rede
const char *REDE_CSV_CONTEUDO =
	"Volt,Veritas,1\n"
	"Veritas,Volt,1,Vermilion,1\n"
	"Vermilion,Veritas,1,Virgo,1\n"
	"Virgo,Vermilion,1,Vulture,1\n"
	"Vulture,Virgo,1,Vagabond,1\n"
	"Vagabond,Vulture,1,Vanguard,1\n"
	"Vanguard,Elysium,1,Voodoo,1,Vagabond,1,Leir,6\n"
	"Voodoo,Vanguard,1,Vendetta,1\n"
	"Vendetta,Voodoo,1,Vesper,1\n"
	"Elysium,Leir,6,Centauri,1,Idris,1,Vanguard,1\n"
	"Nul,Caliban,6,Croshaw,6,Vega,3,Centauri,1\n"
	"Caliban,Viking,3,Orion,3,Oberon,3\n"
	"Viking,Orion,1,Caliban,3\n"
	"Orion,Caliban,3,Tiber,1,Viking,1\n"
	"Tiber,Orion,1,Vector,1,Virgil,1,Oberon,3\n"
	"Vector,Tiber,1,Kellog,3\n"
	"Oberon,Virgil,1,Caliban,3,Vega,1,Tiber,3\n"
	"Vega,Virgil,3,Nul,3,Bremen,1,Oberon,1\n"
	"Bremen,Vega,1,Kallis,1,Tanga,3,Nyx,1\n"
	"Kallis,Oso,1,Bremen,1\n"
	"Oso,Kallis,1,Pyro,6,Castra,6\n"
	"Kellog,Chronos,1,Virgil,3,Odin,1,Vector,3\n"
	"Chronos,Branaugh,3,Kellog,1\n"
	"Virgil,Tiber,1,Oberon,1,Kellog,3,Vega,3,Nyx,3\n"
	"Branaugh,Chronos,3\n"
	"Odin,Kellog,1,Nyx,1,Tanga,3\n"
	"Tanga,Bremen,3,Odin,3\n"
	"Nyx,Bremen,1,Odin,1,Castra,1,Tohil,1,Virgil,3,Pyro,3\n"
	"Tohil,Nyx,1,Virtus,1,Oya,3\n"
	"Pyro,Castra,1,Nyx,3,Stanton,3,Oslo,6,Cano,6,Terra,6,Hadrian,6\n"
	"Cano,Davien,3,Pyro,6\n"
	"Castra,Nyx,1,Oya,1,Pyro,1,Oso,6\n"
	"Virtus,Tohil,1,Trise,1,Eealus,1\n"
	"Trise,Virtus,1,Eealus,3\n"
	"Eealus,Virtus,1,Trise,3,Oya,6,Rihlah,1\n"
	"Oya,Castra,1,Hadrian,1,Tohil,3,Eealus,6,Gurzil,6\n"
	"Rihlah,Eealus,1,Kayfa,1,Gurzil,3,Horus,6\n"
	"Kayfa,Rihlah,1,Horus,3\n"
	"Gurzil,Oya,6,Rihlah,3,Hadrian,1\n"
	"Horus,Kayfa,3,Rihlah,6,Kiel,1\n"
	"Tal,Pallas,1\n"
	"Pallas,Tal,1,Baker,1,Hadur,3\n"
	"Kiel,Horus,1,Hadrian,1,Baker,1\n"
	"Hadrian,Oya,1,Gurzil,1,Terra,1,Kiel,1,Pyro,6\n"
	"Baker,Hadur,1,Kiel,1,Osiris,1,Pallas,1,Tayac,3\n"
	"Hadur,Baker,1,Ayr'ka,1,Pallas,3\n"
	"Ayr'ka,Hadur,1,Indra,1\n"
	"Osiris,Baker,1,Goss,1,Indra,1\n"
	"Indra,Ayr'ka,1,Osiris,1,Kins,1\n"
	"Kins,Indra,1,Charon,6\n"
	"Goss,Osiris,1,Tayac,1,Tyrol,3,Terra,3,Helios,3\n"
	"Tyrol,Charon,1,Goss,3,Helios,6\n"
	"Charon,Tyrol,1,Helios,3,Kins,6,Genesis,1\n"
	"Helios,Taranis,3,Charon,3,Goss,3,Tyrol,6\n"
	"Tayac,Goss,1,Terra,1,Baker,3\n"
	"Terra,Hadrian,1,Tayac,1,Stanton,1,Goss,3,Pyro,6,Magnus,3,Taranis,6\n"
	"Stanton,Terra,1,Magnus,1,Pyro,3\n"
	"Taranis,Ellis,3,Genesis,3,Terra,6,Helios,3\n"
	"Magnus,Stanton,1,Ellis,1,Terra,3\n"
	"Ellis,Magnus,1,Kilian,1,Nexus,1,Taranis,3,Min,6\n"
	"Min,Nexus,1,Ellis,6\n"
	"Nexus,Ellis,1,Min,1,Hades,1,Cathcart,1\n"
	"Kilian,Ellis,1,Davien,1,Cathcart,6\n"
	"Cathcart,Nexus,1,Davien,3,Hades,3,Kilian,6\n"
	"Hades,Nexus,1,Nemo,1,Cathcart,3\n"
	"Nemo,Corel,1,Hades,1,Fora,1\n"
	"Genesis,Charon,1,Corel,1,Taranis,3\n"
	"Corel,Genesis,1,Nemo,1,Geddon,1\n"
	"Geddon,Corel,1,Bacchus,1,Gliese,1\n"
	"Gliese,Geddon,1\n"
	"Bacchus,Geddon,1\n"
	"Fora,Nemo,1,Banshee,1,Rhetor,3\n"
	"Davien,Kilian,1,Ferron,1,Sol,1,Cano,3,Cathcart,3\n"
	"Ferron,Davien,1,Croshaw,1,Idris,3\n"
	"Sol,Davien,1,Croshaw,1\n"
	"Croshaw,Sol,1,Rhetor,1,Ferron,1,Nul,6\n"
	"Rhetor,Croshaw,1,Idris,1,Fora,3\n"
	"Banshee,Fora,1,Garron,1,Leir,1,Tamsa,1,Yulin,6\n"
	"Tamsa,Banshee,1\n"
	"Leir,Banshee,1,Yulin,3,Kabal,3,Vanguard,6,Garron,6,Elysium,6\n"
	"Yulin,Leir,3,Banshee,6\n"
	"Kabal,Leir,3\n"
	"Garron,Banshee,1,Idris,1,Leir,6\n"
	"Idris,Rhetor,1,Garron,1,Elysium,1,Ferron,3\n"
	"Centauri,Nul,1,Elysium,1\n";

// rotas a serem bloqueadas para simulacao de falhas
const char *rotas_bloqueadas[NUM_ROTAS_BLOQUEADAS][2] = {
	{"Elysium", "Idris"},
	{"Idris", "Rhetor"},
	{"Rhetor", "Croshaw"},
	{"Croshaw", "Nul"}
};

int grafo_num_estacoes = 0;
GrafoVertice grafo_estacoes[GRAFO_MAX_ESTACOES];
int rotas_personalizadas_bloqueadas = 0; // numero de bloqueios aplicados

int grafo_estacao_encontrar_ou_criar(const char *nome);
int grafo_estacao_encontrar_id(const char *nome);
void grafo_conexao_adicionar(int origem_id, int destino_id, int peso);
int grafo_conexao_remover(int origem_id, int destino_id);
void rede_grafo_construir(const char *csv_dados);
void rede_grafo_print();
void rede_grafo_free();
void busca_caminho_minimo_dijkstra(int origem_id, int destino_id);
void imprimir_caminho(int atual_id, int *prev);
int grafo_verificar_conectividade(int origem_id, int destino_id);
void dfs_conectividade(int u, int *visitado, int *encontrado, int destino_id);
int menu_bloqueio_personalizado();
void bloquear_rota_unica();
int rede_grafo_encontrar_peso_original(const char *origem, const char *destino);
int grafo_conexao_existe(int origem_id, int destino_id);
void desbloquear_rota_unica();
void desbloquear_rotas_multiplas();
void mostrar_todas_rotas_bloqueadas();
void aplicar_bloqueios_padrao_menu();

int main() {
	setlocale(LC_ALL, "");

	clock_t inicio_total = clock();

	// criacao grafo
	clock_t inicio_construcao = clock();
	rede_grafo_construir(REDE_CSV_CONTEUDO);
	clock_t fim_construcao = clock();

	// inicia a missao de resgate
	int id_terra = grafo_estacao_encontrar_id("Terra");
	int id_centauri = grafo_estacao_encontrar_id("Centauri");

	if (id_terra == -1 || id_centauri == -1) {
		printf("\nErro: Estações Terra ou Centauri não encontradas.\n");
		rede_grafo_free();
		return 1;
	}

	// simulacao de falhas iterativa
	clock_t inicio_falhas = clock();

	int status_menu = menu_bloqueio_personalizado();

	// escolheu 0, encerra o programa
	if (status_menu == 0) {
		rede_grafo_free(); 
		return 0; 
	}

	clock_t fim_falhas = clock();

	// busca de caminho minimo
	printf("\nBusca do caminho mais curto(Dijkstra)\n");
	printf("Origem: Terra (ID %d) -> Destino: Centauri(ID %d)\n", id_terra, id_centauri);
	clock_t inicio_dijkstra = clock();
	busca_caminho_minimo_dijkstra(id_terra, id_centauri);
	clock_t fim_dijkstra = clock();

	// verificar conectividade e rotas de emergencia
	printf("\nVerificação de conectividade\n");
	clock_t inicio_conectividade = clock();
	if (grafo_verificar_conectividade(id_terra, id_centauri)) {
		printf("Conectividade confirmada: Existe uma rota de emergência entre Terra e Centauri.\n");
	} else {
		printf("Falha de conectividade: Nenhuma rota alternativa encontrada.\n");
	}
	clock_t fim_conectividade = clock();

	// imprimir e liberar a memoria
	rede_grafo_free();

	// informacoes de tempo
	clock_t fim_total = clock();
	printf("\nTempos de execução(Em segundos)\n");
	printf("Construção do grafo: %.6f\n", (double)(fim_construcao - inicio_construcao) / CLOCKS_PER_SEC);
	printf("Simulação de falhas: %.6f\n", (double)(fim_falhas - inicio_falhas) / CLOCKS_PER_SEC);
	printf("Algoritmo de Dijkstra: %.6f\n", (double)(fim_dijkstra - inicio_dijkstra) / CLOCKS_PER_SEC);
	printf("Verificação de conectividade: %.6f\n", (double)(fim_conectividade - inicio_conectividade) / CLOCKS_PER_SEC);
	printf("Tempo total da missão: %.6f\n", (double)(fim_total - inicio_total) / CLOCKS_PER_SEC);

	return 0;
}

void aplicar_bloqueios_padrao_menu() {
	printf("\nSimulando falhas na rede com rotas padrão:\n");
	for (int i = 0; i < NUM_ROTAS_BLOQUEADAS; i++) {
		int origem_id = grafo_estacao_encontrar_id(rotas_bloqueadas[i][0]);
		int destino_id = grafo_estacao_encontrar_id(rotas_bloqueadas[i][1]);

		if (origem_id != -1 && destino_id != -1) {
			int removido_origem = grafo_conexao_remover(origem_id, destino_id);
			int removido_destino = grafo_conexao_remover(destino_id, origem_id);

			if (removido_origem == 1 || removido_destino == 1) {
				printf("-> Rota bloqueada: %s <-> %s\n", rotas_bloqueadas[i][0], rotas_bloqueadas[i][1]);
				// Conta como bloqueio personalizado para que o main() não aplique de novo
				rotas_personalizadas_bloqueadas++; 
			} else {
				printf("-> Aviso: Rota %s <-> %s já estava bloqueada.\n", rotas_bloqueadas[i][0], rotas_bloqueadas[i][1]);
			}
		}
	}
}

// interacao para bloquear rotas personalizadas
void bloquear_rota_unica() {
	char origem_nome[20], destino_nome[20];
	int origem_id, destino_id;

	printf("\nBloqueio Personalizado\n");
	printf("Nome da Estação de Origem: ");
	if (scanf("%19s", origem_nome) != 1) {
		printf("Erro na leitura da origem. Tente novamente.\n");
		while (getchar() != '\n'); 
		return;
	}

	printf("Nome da Estação de Destino: ");
	if (scanf("%19s", destino_nome) != 1) {
		printf("Erro na leitura do destino. Tente novamente.\n");
		while (getchar() != '\n');
		return;
	}

	while (getchar() != '\n');

	origem_id = grafo_estacao_encontrar_id(origem_nome);
	destino_id = grafo_estacao_encontrar_id(destino_nome);

	if (origem_id == -1 || destino_id == -1) {
		printf("Erro: Uma ou ambas as estações (%s, %s) não foram encontradas. Nenhum bloqueio realizado.\n", origem_nome, destino_nome);
	} else {
		// tenta remover a rota nos dois sentidos
		int removido_origem = grafo_conexao_remover(origem_id, destino_id);
		int removido_destino = grafo_conexao_remover(destino_id, origem_id);

		// verifica o sucesso de remocao
		if (removido_origem == 1 || removido_destino == 1) {
			printf("Rota bloqueada com sucesso: %s <-> %s\n", origem_nome, destino_nome);
			rotas_personalizadas_bloqueadas++;
		} else {
			printf("Aviso: A rota %s <-> %s não existe ou JÁ ESTAVA BLOQUEADA.\n", origem_nome, destino_nome);
		}
	}
}

// busca o peso original da rota no csv
int rede_grafo_encontrar_peso_original(const char *origem, const char *destino) {
	// alocação de copia dos dados para ser modificada por strtok
	size_t tamanho_dados = strlen(REDE_CSV_CONTEUDO) + 1;
	char *dados_copia = (char*)malloc(tamanho_dados); 

	if (dados_copia == NULL) 
		return -1;

	strcpy(dados_copia, REDE_CSV_CONTEUDO);

	char *linha_ptr = dados_copia; 
	int peso_encontrado = -1;

	// processa linha por linha
	while (linha_ptr != NULL) {
		char *proxima_linha = strchr(linha_ptr, '\n'); 
		if (proxima_linha != NULL) {
			*proxima_linha = '\0'; 
		}

		char *segmento_atual;
		char *token_ptr = linha_ptr;

		// segmentacao da origem(estacao atual)
		segmento_atual = strtok(token_ptr, ","); 
		if (segmento_atual == NULL) {
			linha_ptr = proxima_linha ? (proxima_linha + 1) : NULL;
			continue;
		}

		// se a origem da linha atual é a origem que estamos procurando
		if (strcmp(segmento_atual, origem) == 0) {
			// loop para processar destino e peso
			while ((segmento_atual = strtok(NULL, ",")) != NULL) {
				char *destino_nome = segmento_atual;

				// avanca para o peso(proximo segmento)
				segmento_atual = strtok(NULL, ",");
				if (segmento_atual == NULL) break;

				// se o destino do segmento atual é o destino que estamos procurando
				if (strcmp(destino_nome, destino) == 0) {
					peso_encontrado = atoi(segmento_atual); 
					goto cleanup; // rota encontrada, sai dos loops
				}
			}
		}

		// avanca para proxima linha
		linha_ptr = proxima_linha ? (proxima_linha + 1) : NULL;
	}

cleanup:
	free(dados_copia); 
	return peso_encontrado;
}

// verifica se a conexao(aresta) existe atualmente no grafo
int grafo_conexao_existe(int origem_id, int destino_id) {
	GrafoAresta *atual = grafo_estacoes[origem_id].head_arestas;
	while (atual != NULL) {
		if (atual->destino_id == destino_id) {
			return 1; // encontrada
		}
		atual = atual->prox;
	}
	return 0; // nao encontrada
}

// interacao para desbloquear rota personalizada.
void desbloquear_rota_unica() {
	char origem_nome[20], destino_nome[20];
	int origem_id, destino_id;
	int peso_a_b, peso_b_a;
	int desbloqueado_a_b = 0, desbloqueado_b_a = 0;

	printf("\nDesbloqueio Personalizado\n");
	printf("Nome da Estação de Origem: ");
	if (scanf("%19s", origem_nome) != 1) {
		printf("Erro na leitura da origem. Tente novamente.\n");
		while (getchar() != '\n'); 
		return;
	}

	printf("Nome da Estação de Destino: ");
	if (scanf("%19s", destino_nome) != 1) {
		printf("Erro na leitura do destino. Tente novamente.\n");
		while (getchar() != '\n'); 
		return;
	}

	while (getchar() != '\n');

	origem_id = grafo_estacao_encontrar_id(origem_nome);
	destino_id = grafo_estacao_encontrar_id(destino_nome);

	if (origem_id == -1 || destino_id == -1) {
		printf("Erro: Uma ou ambas as estações (%s, %s) não foram encontradas.\n", origem_nome, destino_nome);
		return;
	}

	if (!grafo_conexao_existe(origem_id, destino_id)) {
		peso_a_b = rede_grafo_encontrar_peso_original(origem_nome, destino_nome);
		if (peso_a_b != -1) {
			grafo_conexao_adicionar(origem_id, destino_id, peso_a_b);
			desbloqueado_a_b = 1;
		}
	}

	if (!grafo_conexao_existe(destino_id, origem_id)) {
		peso_b_a = rede_grafo_encontrar_peso_original(destino_nome, origem_nome);
		if (peso_b_a != -1) {
			grafo_conexao_adicionar(destino_id, origem_id, peso_b_a);
			desbloqueado_b_a = 1;
		}
	}

	// resultado e atualizacao do contador
	if (desbloqueado_a_b || desbloqueado_b_a) {
		printf("Rota desbloqueada com sucesso: %s <-> %s\n", origem_nome, destino_nome);
		// diminui o contador, desde que não seja negativo(para manter a logica do padrao)
		if (rotas_personalizadas_bloqueadas > 0) {
			rotas_personalizadas_bloqueadas--;
		}

	} else {
		printf("Aviso: A rota %s <-> %s já estava aberta ou não existe no mapa original.\n", origem_nome, destino_nome);
	}
}

// permite desbloquear multiplas rotas sequencialmente
void desbloquear_rotas_multiplas() {
	printf("\nModo de desbloqueio múltiplo\n");
	char continuar = 's';
	while (continuar == 's' || continuar == 'S') {
		desbloquear_rota_unica();
		printf("\nDesbloquear outra rota? (s/n): ");
		if (scanf(" %c", &continuar) != 1) {
			continuar = 'n'; 
		}
		while (getchar() != '\n'); 
	}
}

// mostra rotas bloqueadas(apenas rotas personalizadas)
void mostrar_todas_rotas_bloqueadas() {
	printf("\nLista de todas as Rotas Bloqueadas Ativas:\n");
	int bloqueios_encontrados = 0;

	// alocação da copia dos dados para ser modificada pelo strtok
	size_t tamanho_dados = strlen(REDE_CSV_CONTEUDO) + 1;
	char *dados_copia = (char*)malloc(tamanho_dados); 
	if (dados_copia == NULL) {
		printf("Erro de alocação de memória ao verificar rotas originais.\n");
		return;
	}
	strcpy(dados_copia, REDE_CSV_CONTEUDO);

	char *linha_ptr = dados_copia; 

	// processa linha por linha do CSV original
	while (linha_ptr != NULL) {
		char *proxima_linha = strchr(linha_ptr, '\n'); 
		if (proxima_linha != NULL) {
			*proxima_linha = '\0'; 
		}

		// copia temporaria da linha para strtok nao alterar a linha_ptr
		char temp_linha[CSV_LINHA_MAX_COMPRIMENTO];
		if (strlen(linha_ptr) > 0) {
			strcpy(temp_linha, linha_ptr);
		} else {
			linha_ptr = proxima_linha ? (proxima_linha + 1) : NULL;
			continue;
		}

		char *segmento_atual;
		char *origem_nome;
		int origem_id;

		// segmentacao da origem(estacao atual)
		segmento_atual = strtok(temp_linha, ","); 
		if (segmento_atual == NULL) {
			linha_ptr = proxima_linha ? (proxima_linha + 1) : NULL;
			continue;
		}

		origem_nome = segmento_atual;
		origem_id = grafo_estacao_encontrar_id(origem_nome);

		// loop para processar destino e peso(conexoes da origem)
		while ((segmento_atual = strtok(NULL, ",")) != NULL) {
			char *destino_nome = segmento_atual;

			// avanca para o peso(proximo segmento)
			segmento_atual = strtok(NULL, ",");
			if (segmento_atual == NULL) break;

			// peso é ignorado
			int destino_id = grafo_estacao_encontrar_id(destino_nome);

			if (origem_id != -1 && destino_id != -1) {
				// checa se a rota original(origem -> destino) nao existe mais no grafo
				if (!grafo_conexao_existe(origem_id, destino_id)) {
					printf("- Rota bloqueada: %s -> %s\n", origem_nome, destino_nome);
					bloqueios_encontrados++;
				}
			}
		}

		// avanca para proxima linha
		linha_ptr = proxima_linha ? (proxima_linha + 1) : NULL;
	}

	free(dados_copia); 

	if (bloqueios_encontrados == 0) {
		printf("Nenhuma rota está bloqueada no momento. O grafo está completo.\n");
	} else {
		printf("-----------------------------------------\n");
		printf("Total de rotas bloqueadaS: %d\n", bloqueios_encontrados);
	}
}

// menu
int menu_bloqueio_personalizado() {
	int escolha = -1;

	printf("\nMenu de Simulação de Falhas - Bloqueio de Rotas");

	while (escolha != 1 && escolha != 0) {
		printf("\n-------------------------------------------------");
		printf("\nRotas personalizadas bloqueadas ativas: %d\n", rotas_personalizadas_bloqueadas);
		printf("-------------------------------------------------\n");
		printf("1. Executar missão.\n");
		printf("2. Bloquear uma rota personalizada(Origem <-> Destino).\n");
		printf("3. Bloquear multiplas rotas sequencialmente.\n");
		printf("4. Desbloquear uma rota personalizada.\n");
		printf("5. Desbloquear multiplas rotas sequencialmente.\n");
		printf("-------------------------------------------------\n");
		printf("6. Mostrar Lista de Estações e IDs.\n");
		printf("7. Mostrar todas as rotas bloqueadas ativas.\n");
		printf("8. Aplicar Falhas Padrão.\n");
		printf("0. Sair do Programa.\n"); 
		printf("Escolha: ");

		if (scanf("%d", &escolha) != 1) { // checa se foi lido com sucesso ou nao
			printf("Entrada inválida. Por favor, digite um número.\n");
			while (getchar() != '\n'); // limpar buffer
			continue;
		}

		// limpar o buffer de entrada dps da leitura
		while (getchar() != '\n');

		switch (escolha) {
		case 1:
			// sai do loop e roda missao
			printf("\nIniciando missão...\n");
			return 1; 

		case 2:
			bloquear_rota_unica();
			break;

		case 3:
			printf("\nModo de bloqueio múltiplo.\n");
			char continuar_b = 's';
			while (continuar_b == 's' || continuar_b == 'S') {
				bloquear_rota_unica();
				printf("\nBloquear outra rota? (s/n): ");
				if (scanf(" %c", &continuar_b) != 1) { // checa se foi lido com sucesso ou nao
					continuar_b = 'n'; // usa 'n' em caso de erro de leitura
				}
				while (getchar() != '\n'); // limpar buffer
			}
			break;

		case 4:
			desbloquear_rota_unica();
			break;

		case 5:
			desbloquear_rotas_multiplas();
			break;

		case 6:
			rede_grafo_print();
			break;

		case 7:
			mostrar_todas_rotas_bloqueadas();
			break;

		case 8:
			aplicar_bloqueios_padrao_menu();
			break;

		case 0:
			// sai do programa
			printf("\nMissão cancelada. Encerrando programa.\n");
			return 0;

		default:
			printf("Opção inválida. Tente novamente.\n");
			break;
		}

	escolha = -1;
	}
	return 1;
}

// encontra id das estacoes 
int grafo_estacao_encontrar_id(const char *nome) {
	for (int i = 0; i < grafo_num_estacoes; i++) {
		if (strcmp(grafo_estacoes[i].nome, nome) == 0) {
			return i;
		}
	}
	return -1;
}

void busca_caminho_minimo_dijkstra(int origem_id, int destino_id) {
	int dist[GRAFO_MAX_ESTACOES]; // acumula custos para cada estacao
	int prev[GRAFO_MAX_ESTACOES]; // gurdar id estacao da estacao anterior com caminho menos curto caso tenha
	int visitado[GRAFO_MAX_ESTACOES] = {0}; // marca se a procura de rotas de estacao finalizou, 0 = nao, 1 = sim

	// inicializacao
	for (int i = 0; i < grafo_num_estacoes; i++) {
		dist[i] = INT_MAX;
		prev[i] = -1; // estacao anterior é desconhecida
	}
	dist[origem_id] = 0;

	// prox estacao para ser visitada
	for (int count = 0; count < grafo_num_estacoes - 1; count++) {
		int u = -1; // id inicial estacao escolhida
		int min_dist = INT_MAX; // valor de menor distancia ate agora

		// le o dist de todas estacoes nao visitadas
		for (int i = 0; i < grafo_num_estacoes; i++) {
			// encontra o vertice nao visitado com que tenha menor distancia
			if (!visitado[i] && dist[i] < min_dist) { // seta a menor distancia e armazena o id da estacao em u
				min_dist = dist[i];
				u = i; 
			}
		}

		if (u == -1) // todos os nos restantes sao inacessiveis
			break;

		visitado[u] = 1;

		// ver se a estacao u escolhida fornece o melhor caminho
		GrafoAresta *atual = grafo_estacoes[u].head_arestas;
		while (atual != NULL) {
			int v = atual->destino_id;
			int peso = atual->peso_risco; // peso cada aresta

			// atualiza distancia caso o caminho novo seja melhor que o existente
			if (!visitado[v] && dist[u] != INT_MAX && (long long)dist[u] + peso < dist[v]) { 
				dist[v] = dist[u] + peso;
				prev[v] = u;
			}
			atual = atual->prox;
		}
	}

	// imprimir o resultado
	if (dist[destino_id] == INT_MAX) {
		printf("Caminho não encontrado(Inacessivel).\n");
	} else {
		printf("Caminho mínimo(Risco Total: %d): ", dist[destino_id]);
		imprimir_caminho(destino_id, prev);
		printf("\n");
	}
}

// funcao auxiliar recursiva para imprimir o caminho
void imprimir_caminho(int atual_id, int *prev) {
	if (prev[atual_id] != -1) {
		imprimir_caminho(prev[atual_id], prev);
		printf(" -> ");
	}
	printf("%s", grafo_estacoes[atual_id].nome);
}

// funcao para remover aresta(simulando falha)
int grafo_conexao_remover(int origem_id, int destino_id) {
	GrafoAresta *atual = grafo_estacoes[origem_id].head_arestas;
	GrafoAresta *anterior = NULL;

	while (atual != NULL) {
		if (atual->destino_id == destino_id) {
			// remove o vertice da lista
			if (anterior == NULL) {
				grafo_estacoes[origem_id].head_arestas = atual->prox;
			} else {
				// vertice no meio ou fim
				anterior->prox = atual->prox;
			}
			free(atual);
			return 1; // rota removida
		}
		anterior = atual;
		atual = atual->prox;
	}
	return 0; // rota nao encontrada
}

// função DFS auxiliar para verificar a conectividade
void dfs_conectividade(int u, int *visitado, int *encontrado, int destino_id) {
	visitado[u] = 1;
	if (u == destino_id) {
		*encontrado = 1;
		return;
	}
	if (*encontrado) return;

	GrafoAresta *atual = grafo_estacoes[u].head_arestas;
	while (atual != NULL) {
		int v = atual->destino_id;
		if (!visitado[v]) {
			dfs_conectividade(v, visitado, encontrado, destino_id);
		}
		atual = atual->prox;
	}
}

// funcao para verificar a conectividade
int grafo_verificar_conectividade(int origem_id, int destino_id) {
	int visitado[GRAFO_MAX_ESTACOES] = {0};
	int encontrado = 0;

	dfs_conectividade(origem_id, visitado, &encontrado, destino_id);

	return encontrado;
}

int grafo_estacao_encontrar_ou_criar(const char *nome) {
	// tenta encontrar estacao existente
	for (int i = 0; i < grafo_num_estacoes; i++) {
		if (strcmp(grafo_estacoes[i].nome, nome) == 0) {
			return i;
		}
	}

	// caso nao encontrar cria uma nova
	if (grafo_num_estacoes < GRAFO_MAX_ESTACOES) {
		strcpy(grafo_estacoes[grafo_num_estacoes].nome, nome);
		grafo_estacoes[grafo_num_estacoes].head_arestas = NULL;

		return grafo_num_estacoes++;
	}

	return -1; // caso atingir capacidade maxima
}

void grafo_conexao_adicionar(int origem_id, int destino_id, int peso) {
	// alocacao e checagem da memoria para nova conexao
	GrafoAresta *nova_conexao = (GrafoAresta*)malloc(sizeof(GrafoAresta));

	if (nova_conexao == NULL) {
		printf("Erro: Falha ao alocar memória para a aresta!\n");
		return;
	}

	// preenche campos
	nova_conexao->destino_id = destino_id;
	nova_conexao->peso_risco = peso;

	// adiciona no inicio da lista de arestas da estacao de origem
	nova_conexao->prox = grafo_estacoes[origem_id].head_arestas;
	grafo_estacoes[origem_id].head_arestas = nova_conexao;

}

void rede_grafo_construir(const char *csv_dados) {
	size_t tamanho_dados = strlen(csv_dados) + 1;

	char *dados_copia = (char*)malloc(tamanho_dados); 

	if (dados_copia == NULL) {
		printf("Erro: Falha na alocação de memória para a cópia dos dados!\n");
		return;
	}

	strcpy(dados_copia, csv_dados);

	char *linha = dados_copia; 

	// processa linha por linha
	while (linha != NULL) {
		char *proxima_linha = strchr(linha, '\n'); 

		if (proxima_linha != NULL) {
			*proxima_linha = '\0'; 
		}

		char *segmento_atual;
		char *origem_nome;
		int origem_id;

		// segmentacao da origem
		segmento_atual = strtok(linha, ","); 

		if (segmento_atual != NULL) {
			origem_nome = segmento_atual;
			origem_id = grafo_estacao_encontrar_ou_criar(origem_nome);
		} else {
			linha = proxima_linha ? (proxima_linha + 1) : NULL;
			continue;
		}

		// loop para processar destino e peso
		while ((segmento_atual = strtok(NULL, ",")) != NULL) {
			char *destino_nome = segmento_atual;

			// avanca para o peso(proximo segmento)
			segmento_atual = strtok(NULL, ",");
			if (segmento_atual == NULL) break;

			int peso = atoi(segmento_atual); 

			int destino_id = grafo_estacao_encontrar_ou_criar(destino_nome);
			if (origem_id != -1 && destino_id != -1) {
				grafo_conexao_adicionar(origem_id, destino_id, peso);
			}
		}

		// avanca para proxima linha
		linha = proxima_linha ? (proxima_linha + 1) : NULL;
	}

	free(dados_copia); 
	printf("Construção da rede concluída com sucesso. Total de estações: %d\n", grafo_num_estacoes);
}

void rede_grafo_print() {
	printf("\nLista de adjacência construida(%d Estações)\n", grafo_num_estacoes);
	for (int i = 0; i < grafo_num_estacoes; i++) {
		printf("[%d] Estação %s:", i, grafo_estacoes[i].nome);
		GrafoAresta *atual = grafo_estacoes[i].head_arestas;

		while (atual != NULL) {
			printf(" --> %s (Custo: %d)", grafo_estacoes[atual->destino_id].nome, atual->peso_risco);
			atual = atual->prox;
		}
		printf("\n");
	}
}

void rede_grafo_free() {
	printf("\nIniciando liberação de memória dinâmica.\n");
	for (int i = 0; i < grafo_num_estacoes; i++) {
		GrafoAresta *atual = grafo_estacoes[i].head_arestas;
		GrafoAresta *proximo;

		while (atual != NULL) {
			proximo = atual->prox;
			free(atual);
			atual = proximo;
		}
		grafo_estacoes[i].head_arestas = NULL; 
	}
	printf("Memória liberada com sucesso.\n");
}