CC     = gcc
CFLAGS = -O2 -Wall -Wextra

all: teste_equivalencia contador experimento

teste_equivalencia: teste_equivalencia.c selecao_versoes.c selecao_versoes.h
	$(CC) $(CFLAGS) -o $@ teste_equivalencia.c selecao_versoes.c

# contador: compilado COM -DCONTAR (conta primitivas)
contador: contador.c selecao_versoes.c selecao_versoes.h
	$(CC) $(CFLAGS) -DCONTAR -o $@ contador.c selecao_versoes.c

# experimento: compilado SEM -DCONTAR (codigo limpo para cronometrar)
experimento: experimento.c selecao_versoes.c selecao_versoes.h
	$(CC) $(CFLAGS) -o $@ experimento.c selecao_versoes.c

teste: teste_equivalencia contador
	./teste_equivalencia
	./contador

resultados.csv: experimento
	./experimento > resultados.csv

graficos: resultados.csv
	python3 grafico_experimento.py resultados.csv

clean:
	rm -f teste_equivalencia contador experimento resultados.csv *.png ganho_total.txt
