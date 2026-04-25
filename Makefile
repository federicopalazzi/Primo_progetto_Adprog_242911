all: progetto

help:
	@echo ========================================
	@echo Target disponibili:
	@echo ========================================
	@echo make              - Default (v2alt2_static, 10 runs, 1 cols, 4 threads, 1 chunk)
	@echo make old	 		- v2alt
	@echo make mod			- v2alt2_mod, che contiene modifiche alla condivisione dati nel parallelismo
	@echo make base			- v2alt2 con i contatori in private, invece che firstprivate
	@echo make guided       - v2alt2_guided 
	@echo make dynamic      - v2alt2_dynamic
	@echo make static       - v2alt2_static (default)
	@echo make run_single   - Single execution
	@echo make run_multi    - Multiple executions (10x)
	@echo ========================================
	@echo Parametri: COLS=1, THREADS=4, CHUNKS=1, INPUT_FILE=prova5.txt, OUTPUT_FILE=risultato5alt2.txt
	@echo Esempio: make guided COLS=1 THREADS=8 CHUNKS=1 
	@echo ========================================
	@echo Per la scelta di file diversi da default, le opzioni sono prova2,3,4. Solo con make mod l'input viene forzato a prova3.txt
	@echo (Anche l'output viene forzato a risultato_mod.txt, per non confonderlo con gli altri)


CC = g++
FLAGS = -fopenmp
COLS ?= 1
THREADS ?= 4
CHUNKS ?= 1
INPUT_FILE ?= prova5.txt
OUTPUT_FILE ?= risultato5alt2.txt


progetto: compile_static run_multi

old: compile_old run_multi
mod: compile_mod run_multi_mod
base: compile_base run_multi

guided: compile_guided run_multi
dynamic: compile_dynamic run_multi
static: compile_static run_multi

compile_guided: progetto_v2alt2_guided.cpp
	$(CC) $(FLAGS) progetto_v2alt2_guided.cpp -o progetto

compile_dynamic: progetto_v2alt2_dynamic.cpp
	$(CC) $(FLAGS) progetto_v2alt2_dynamic.cpp -o progetto

compile_static: progetto_v2alt2_static.cpp
	$(CC) $(FLAGS) progetto_v2alt2_static.cpp -o progetto

compile_old: progetto_v2alt.cpp
	$(CC) $(FLAGS) progetto_v2alt.cpp -o progetto

compile_mod: progetto_v2alt2_mod.cpp
	$(CC) $(FLAGS) progetto_v2alt2_mod.cpp -o progetto

compile_base: progetto_v2alt2.cpp
	$(CC) $(FLAGS) progetto_v2alt2.cpp -o progetto

run_single:
	.\progetto $(INPUT_FILE) $(OUTPUT_FILE) $(COLS) $(THREADS) $(CHUNKS)

run_multi:
	@echo Esecuzione di 10 iterazioni con COLS=$(COLS) THREADS=$(THREADS) CHUNKS=$(CHUNKS)...
	.\progetto $(INPUT_FILE) $(OUTPUT_FILE) $(COLS) $(THREADS) $(CHUNKS)
	.\progetto $(INPUT_FILE) $(OUTPUT_FILE) $(COLS) $(THREADS) $(CHUNKS)
	.\progetto $(INPUT_FILE) $(OUTPUT_FILE) $(COLS) $(THREADS) $(CHUNKS)
	.\progetto $(INPUT_FILE) $(OUTPUT_FILE) $(COLS) $(THREADS) $(CHUNKS)
	.\progetto $(INPUT_FILE) $(OUTPUT_FILE) $(COLS) $(THREADS) $(CHUNKS)
	.\progetto $(INPUT_FILE) $(OUTPUT_FILE) $(COLS) $(THREADS) $(CHUNKS)
	.\progetto $(INPUT_FILE) $(OUTPUT_FILE) $(COLS) $(THREADS) $(CHUNKS)
	.\progetto $(INPUT_FILE) $(OUTPUT_FILE) $(COLS) $(THREADS) $(CHUNKS)
	.\progetto $(INPUT_FILE) $(OUTPUT_FILE) $(COLS) $(THREADS) $(CHUNKS)
	.\progetto $(INPUT_FILE) $(OUTPUT_FILE) $(COLS) $(THREADS) $(CHUNKS)
	@echo Finito

run_multi_mod:
	@echo Esecuzione di 10 iterazioni con prova3.txt, COLS=$(COLS) THREADS=$(THREADS) CHUNKS=$(CHUNKS)...
	.\progetto prova3.txt risultato_mod.txt $(COLS) $(THREADS) $(CHUNKS)
	.\progetto prova3.txt risultato_mod.txt $(COLS) $(THREADS) $(CHUNKS)
	.\progetto prova3.txt risultato_mod.txt $(COLS) $(THREADS) $(CHUNKS)
	.\progetto prova3.txt risultato_mod.txt $(COLS) $(THREADS) $(CHUNKS)
	.\progetto prova3.txt risultato_mod.txt $(COLS) $(THREADS) $(CHUNKS)
	.\progetto prova3.txt risultato_mod.txt $(COLS) $(THREADS) $(CHUNKS)
	.\progetto prova3.txt risultato_mod.txt $(COLS) $(THREADS) $(CHUNKS)
	.\progetto prova3.txt risultato_mod.txt $(COLS) $(THREADS) $(CHUNKS)
	.\progetto prova3.txt risultato_mod.txt $(COLS) $(THREADS) $(CHUNKS)
	.\progetto prova3.txt risultato_mod.txt $(COLS) $(THREADS) $(CHUNKS)
	@echo Finito

clean:
	del /q progetto.exe

.PHONY: all help old mod base guided dynamic static compile_guided compile_dynamic compile_static compile_old compile_mod compile_base run_single run_multi clean