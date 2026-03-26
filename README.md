# Memory-managed restaurant reservations

Questo progetto mira a creare un sistema di gestione per un ristorante che si occupi dell'assegnazione dei tavoli, di una lista d'attesa dinamica e del ciclo di vita dei clienti utilizzando esclusivamente smart pointers in `C++`.

---

## Architettura

Il sistema è suddiviso in tre componenti principali, ognuno con una precisa logica di gestione della memoria:

### 1. Classe `Table`

Vengono rappresentati i tavoli fisici del ristorante.

- **Tecnica:** Gestiti tramite `std::unique_ptr`.

- **Motivi:** Un tavolo è una risorsa univoca che appartiene solo al ristorante. L'uso di `unique_ptr` garantisce la **proprietà esclusiva** (Exclusive Ownership). Quando l'oggetto `Restaurant` viene distrutto, tutti i tavoli vengono deallocati automaticamente senza rischi di memory leak.

### 2. Classe `Customer`

Rappresenta i clienti del sistema. 

- **Tecnica:** Gestiti tramite `std::shared_ptr`.

- **Motivi:** I dati di un cliente possono essere necessari a più componenti contemporaneamente (es. il tavolo assegnato, la lista d'attesa, il sistema di pagamento). `shared_ptr` implementa la **proprietà condivisa**, mantenendo in vita l'oggetto finché esiste almeno un riferimento attivo.

### 3. Classe `Restaurant`

La classe dove si coordinano tavoli e clienti.

- **Waitlist:** Implementata con `std::vector<std::weak_ptr<Customer>>`.

- **Motivi:** Per evitare **dipendenze circolari**. Un `weak_ptr` permette di osservare se un cliente è ancora nel sistema senza impedirne la distruzione se questo decide di lasciare il ristorante.

---

### Sicurezza della Memoria (Smart Pointers)

- **`std::make_unique` / `std::make_shared`**: Utilizzati per un'allocazione atomica ed efficiente, migliorando le prestazioni e la sicurezza in caso di eccezioni.

- **`lock()` su weak_ptr**: Prima di accedere a un cliente in lista d'attesa, il sistema verifica la validità del puntatore tramite `.lock()`, prevenendo crash dovuti a puntatori a memoria già liberata (Dangling Pointers).

---

## Testing

Per testare il progetto basta compilare da terminale tutti i file (hpp e cpp) con `g++ -std=c++17 *.cpp -o restaurant_app` da bash (terminale) ed eseguire in `./restaurant_MM` o il nome che le darete.
