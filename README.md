# LSN_2023

Esercizi del corso di "Laboratorio di simulazione numerica", anno accademico 2022/2023.

- [LSN\_2023](#lsn_2023)
  - [Struttura del repository](#struttura-del-repository)
  - [Prerequisiti](#prerequisiti)
    - [Armadillo](#armadillo)
    - [Python](#python)
  - [Eseguire le simulazioni](#eseguire-le-simulazioni)

## Struttura del repository

- Gli esercizi si trovano nelle cartelle `01`, `02`, ... e all'interno ci sono:
  - I sorgenti `.cpp` con il relativo `Makefile`.
  - Un file `{NUMBER}.ipynb` con il riassunto e i grafici degli esercizi.
  - Un file `LSN_Exercises_{NUMBER}.ipynb` con il testo degli esercizi.
  - Una cartella `data` con tutti i csv contenenti i dati delle simulazioni già svolte.
  - Una eventuale cartella `input` nel caso vi siano molti dati di input.

- La cartella `rnd` contiene il codice del generatore di numeri casuali.

- La cartella `utils` contiene codice utile riutilizzabile nei vari esercizi.

## Prerequisiti

### Armadillo

Ubuntu:

```
sudo apt install libarmadillo-dev
```

macOS:

```
brew install armadillo
```

### Python

È stato usato Python 3.12.12.

Installazione:

- Il metodo preferito è tramite `uv`. È presente anche un file `.python-version` usato da `uv` per pinnare la versione.

  ```
  uv venv
  source .venv/bin/activate
  uv pip install -r requirements.txt
  ```

- Mediante il modulo standard `venv` di python:

  ```
  python3.21 -m venv .venv
  source .venv/bin/activate
  pip install -r requirements.txt
  ```

## Eseguire le simulazioni

All'interno del repository vi sono solo i sorgenti e i dati finali. Per rieseguire le simulazioni, è necessario ricompilare il codice ed eseguirlo nuovamente usando il comando `make`. I possibili target del comando `make` sono:

- `all` (default, equivalente a `make` e basta): compila ed esegue tutti i file nella cartella corrente e nelle sottocartelle.
- `build`: compila tutti i file nella cartella corrente e nelle sottocartelle.
- `clean`: rimuove tutti i file di compilazione, i programmi compilati e l'eventuale stato salvato del generatore, ma mantiene i dati delle simulazioni.
- `clean-all`: come sopra, ma elimina anche i dati delle simulazioni.
- `xx.y` (e.g. `01.1`): compila ed esegue l'esercizio selezionato; disponibile solo nei Makefile interni.
- `xx.y.exe` (e.g. `01.1.exe`): compila l'esercizio selezionato; disponibile solo nei Makefile interni.

- Recarsi nella root del repository ed eseguire il comando `make -j$(nproc)` (o solo `make` se si vuole disabilitare la compilazione ed esecuzione in parallelo): questo farà partire compilazione ed esecuzione di tutte le simulazioni in C++ di tutte le lezioni.

- Recarsi nella cartella di interesse ed eseguire il comando `make -j$(nproc)` (o solo `make` se si vuole disabilitare la compilazione ed esecuzione in parallelo): questo farà partire compilazione ed esecuzione di tutte le simulazioni in C++ della lezione corrente.

I notebook di jupyter non verranno toccati. Per aggiornarli con i nuovi dati, basta rieseguire tutte le celle da zero.
