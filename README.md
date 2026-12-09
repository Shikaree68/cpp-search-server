<p align="center"><sub><b>Русский</b> · <a href="#english">English</a></sub></p>

# cpp-search-server

[![CI](https://github.com/Shikaree68/cpp-search-server/actions/workflows/ci.yml/badge.svg)](https://github.com/Shikaree68/cpp-search-server/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)

Поисковый сервер на C++17: хранит документы, разбирает запросы на слова,
учитывает стоп-слова и минус-слова, ранжирует результаты по TF-IDF и умеет
искать последовательно и параллельно.

## Возможности

- Добавление и удаление документов, статусы `ACTUAL`, `IRRELEVANT`, `BANNED`,
  `REMOVED`.
- Поиск по запросу с минус-словами (`кот -пёс`) и стоп-словами.
- Ранжирование по TF-IDF и ограничение выдачи `MAX_RESULT_DOCUMENT_COUNT`.
- Фильтрация по статусу и пользовательскому предикату.
- Очередь запросов и пагинация результатов.
- Параллельный поиск через `std::execution::par` и `ConcurrentMap`.
- Удаление дубликатов документов.
- `main.cpp` — бенчмарк: генерирует 10 000 документов и 100 запросов,
  запускает последовательный и параллельный поиск и печатает время.

## Сборка

```bash
cd search-server
g++ -std=c++17 -O2 *.cpp -o search-server
./search-server
```

На Linux с libstdc++ для `std::execution::par` может понадобиться TBB:
добавьте `-ltbb`, если линковщик сообщает об отсутствии символов TBB.

## Использование

```cpp
#include "search_server.h"

SearchServer server("и в на с"s);
server.AddDocument(1, "кот и пёс", DocumentStatus::ACTUAL, {1, 2, 3});
server.AddDocument(2, "кот на крыше", DocumentStatus::ACTUAL, {4, 5});

for (const Document& doc : server.FindTopDocuments("кот -пёс")) {
    // doc.id, doc.relevance, doc.rating
}
```

## Структура

- `search_server.*` — ядро поиска и ранжирование.
- `process_queries.*` — пакетная обработка запросов.
- `request_queue.*`, `paginator.h` — очередь и пагинация.
- `concurrent_map.h` — потокобезопасная карта для параллельного поиска.
- `document.*`, `string_processing.*` — документы и разбор строк.
- `test_framework.h` — минимальный фреймворк для проверок.
- `main.cpp` — бенчмарк.

## English

A C++17 search server: documents with statuses, stop words, minus words,
TF-IDF ranking, request queue, pagination, duplicate removal and parallel
search via `std::execution::par` with a concurrent map. Build with
`cd search-server && g++ -std=c++17 -O2 *.cpp -o search-server` (add `-ltbb` if
your libstdc++ needs it for parallel algorithms).

## Лицензия

MIT — см. [LICENSE](LICENSE).
