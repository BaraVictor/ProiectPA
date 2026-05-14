-- Crearea bazei de date (daca nu exista deja)
CREATE DATABASE IF NOT EXISTS gamification_db;
USE gamification_db;

-- Tabelul pentru dicționarul de cuvinte
CREATE TABLE IF NOT EXISTS Dictionary (
                                          id INT AUTO_INCREMENT PRIMARY KEY,
                                          word VARCHAR(50) NOT NULL,
    clue TEXT NOT NULL,
    module_name VARCHAR(50) NOT NULL
    );

-- Tabelul pentru Crossword-urile salvate de instructori
CREATE TABLE IF NOT EXISTS SavedGrids (
                                          id INT AUTO_INCREMENT PRIMARY KEY,
                                          name VARCHAR(100) NOT NULL,
    words_ids TEXT NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
    );

-- Curățăm tabelul înainte de a insera pentru a evita duplicatele la rulări multiple
TRUNCATE TABLE Dictionary;

-- Inserarea celor 50 de cuvinte pentru Modulul 7
INSERT INTO Dictionary (word, clue, module_name) VALUES
                                                     ('SEO', 'Optimizarea pentru motoarele de cautare folosind cuvinte cheie.', 'Modulul 7'),
                                                     ('HTML', 'Format universal de continut, vizualizat usor pe orice platforma.', 'Modulul 7'),
                                                     ('CLOUD', 'Stocare online centralizata (ex. Google Drive).', 'Modulul 7'),
                                                     ('KPI', 'Indicatori de performanta pentru masurarea succesului digital.', 'Modulul 7'),
                                                     ('ANALYTICS', 'Instrumente pentru a intelege interactiunea utilizatorilor.', 'Modulul 7'),
                                                     ('MULTIMEDIA', 'Imagini, audio si video adaugate pentru engagement.', 'Modulul 7'),
                                                     ('READABILITY', 'Usurinta cu care textul poate fi citit si parcurs.', 'Modulul 7'),
                                                     ('ENGAGEMENT', 'Nivelul de implicare si atentie al publicului tau.', 'Modulul 7'),
                                                     ('INTEGRATION', 'Conectarea continutului cross-platform pe mai multe retele.', 'Modulul 7'),
                                                     ('BACKTRACKING', 'Algoritm care cauta solutii prin incercari si erori.', 'Modulul 7'),
                                                     ('FEEDBACK', 'Reactia utilizatorilor, cruciala pentru imbunatatire.', 'Modulul 7'),
                                                     ('JARGON', 'Termeni tehnici greoi care ar trebui evitati in texte.', 'Modulul 7'),
                                                     ('ACCURACY', 'Asigurarea ca informatia este corecta si actualizata.', 'Modulul 7'),
                                                     ('RELEVANCE', 'Importanta continutului pentru publicul tinta ales.', 'Modulul 7'),
                                                     ('METADATA', 'Informatii invizibile care descriu continutul paginii.', 'Modulul 7'),
                                                     ('ACCESSIBILITY', 'Accesibilitatea continutului pentru persoanele cu dizabilitati.', 'Modulul 7'),
                                                     ('TYPOGRAPHY', 'Arta si tehnica de aranjare a caracterelor de text.', 'Modulul 7'),
                                                     ('INFOGRAPHIC', 'Reprezentare vizuala a informatiilor sau datelor.', 'Modulul 7'),
                                                     ('PODCAST', 'Format audio digital disponibil pentru descarcare sau streaming.', 'Modulul 7'),
                                                     ('STRATEGY', 'Planul pe termen lung pentru atingerea obiectivelor digitale.', 'Modulul 7'),
                                                     ('CONVERSION', 'Actiunea dorita efectuata de un utilizator (ex. cumparare).', 'Modulul 7'),
                                                     ('TRAFFIC', 'Volumul de vizitatori care acceseaza o platforma digitala.', 'Modulul 7'),
                                                     ('BACKLINK', 'Link de pe un alt site care trimite catre site-ul tau.', 'Modulul 7'),
                                                     ('DOMAIN', 'Adresa unica a unui site pe internet.', 'Modulul 7'),
                                                     ('HOSTING', 'Serviciul care permite stocarea site-ului pe un server.', 'Modulul 7'),
                                                     ('BANDWIDTH', 'Capacitatea de transfer de date a unei conexiuni.', 'Modulul 7'),
                                                     ('ENCRYPTION', 'Protejarea datelor prin transformarea lor in cod.', 'Modulul 7'),
                                                     ('FIREWALL', 'Sistem de securitate care monitorizeaza traficul de retea.', 'Modulul 7'),
                                                     ('COOKIES', 'Date mici salvate de browser pentru a retine preferinte.', 'Modulul 7'),
                                                     ('UI', 'Interfata prin care un utilizator interactioneaza cu aplicatia.', 'Modulul 7'),
                                                     ('UX', 'Experienta totala a utilizatorului la folosirea unui produs.', 'Modulul 7'),
                                                     ('SITEMAP', 'Lista ierarhica a tuturor paginilor dintr-un site.', 'Modulul 7'),
                                                     ('WIREFRAME', 'Scheletul vizual simplificat al unei pagini web.', 'Modulul 7'),
                                                     ('PROTOTYPE', 'Model preliminar al unui produs pentru testare.', 'Modulul 7'),
                                                     ('PERSONA', 'Profil fictiv al utilizatorului ideal pentru strategie.', 'Modulul 7'),
                                                     ('MOCKUP', 'Design vizual detaliat al interfetei, fara functionalitate.', 'Modulul 7'),
                                                     ('VECTOR', 'Format de imagine care nu isi pierde calitatea la scalare.', 'Modulul 7'),
                                                     ('RASTER', 'Imagine formata din pixeli (ex. JPEG, PNG).', 'Modulul 7'),
                                                     ('RESOLUTION', 'Claritatea unei imagini, masurata in numarul de pixeli.', 'Modulul 7'),
                                                     ('DPI', 'Dots per inch, masura a calitatii pentru imprimare.', 'Modulul 7'),
                                                     ('PALETTE', 'Grupul de culori ales pentru un design unitar.', 'Modulul 7'),
                                                     ('CONTRAST', 'Diferenta de luminozitate dintre text si fundal.', 'Modulul 7'),
                                                     ('ALIGNMENT', 'Pozitionarea elementelor fata de margini sau alte obiecte.', 'Modulul 7'),
                                                     ('PROXIMITY', 'Gruparea elementelor similare pentru o logica vizuala.', 'Modulul 7'),
                                                     ('REPETITION', 'Folosirea constanta a unor elemente pentru unitate vizuala.', 'Modulul 7'),
                                                     ('CONSISTENCY', 'Mentinerea aceluiasi stil pe toate paginile platformei.', 'Modulul 7'),
                                                     ('WHITESPACE', 'Spatiul gol care permite continutului sa respire.', 'Modulul 7'),
                                                     ('HIERARCHY', 'Aranjarea elementelor in ordinea importantei lor.', 'Modulul 7'),
                                                     ('BREADCRUMB', 'Calea de navigare care arata locatia curenta a paginii.', 'Modulul 7'),
                                                     ('CONTENT', 'Informatiile si experientele oferite pe o platforma.', 'Modulul 7');