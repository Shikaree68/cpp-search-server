#include <execution>
#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

#include "document.h"
#include "search_server.h"

using namespace std::literals;

void PrintResults(std::string_view title, const std::vector<Document>& documents) {
    std::cout << title << " (" << documents.size() << ")\n";
    for (const Document& document : documents) {
        std::cout << "  id=" << document.id
                  << " relevance=" << std::fixed << std::setprecision(6) << document.relevance
                  << " rating=" << document.rating << '\n';
    }
    if (documents.empty()) {
        std::cout << "  <no documents>\n";
    }
}

int main() {
    SearchServer server("и в на с"sv);

    server.AddDocument(1, "кот и пёс"sv, DocumentStatus::ACTUAL, {5, 4, 4});
    server.AddDocument(2, "кот на крыше"sv, DocumentStatus::ACTUAL, {5, 5});
    server.AddDocument(3, "пёс и кот"sv, DocumentStatus::ACTUAL, {3, 3, 4});
    server.AddDocument(4, "собака во дворе"sv, DocumentStatus::ACTUAL, {4});
    server.AddDocument(5, "кот в бане"sv, DocumentStatus::BANNED, {5});

    std::cout << "Documents in the index: " << server.GetDocuments().size() << "\n\n";

    PrintResults("Query: кот", server.FindTopDocuments("кот"sv));
    PrintResults("Query: кот -пёс", server.FindTopDocuments("кот -пёс"sv));
    PrintResults("Query: кот пёс", server.FindTopDocuments("кот пёс"sv));
    PrintResults("Query: кот, only BANNED", server.FindTopDocuments("кот"sv, DocumentStatus::BANNED));
    PrintResults("Query: кот, rating >= 5", server.FindTopDocuments("кот"sv,
        [](int, DocumentStatus, int rating) { return rating >= 5; }));

    const auto [words, status] = server.MatchDocument("кот -пёс"sv, 2);
    std::cout << "\nMatchDocument(2, \"кот -пёс\"): status="
              << (status == DocumentStatus::ACTUAL ? "ACTUAL" : "OTHER")
              << ", words=";
    for (std::string_view word : words) {
        std::cout << word << ' ';
    }
    std::cout << '\n';

    const auto parallel = server.FindTopDocuments(std::execution::par, "кот"sv);
    std::cout << "Parallel search returned " << parallel.size() << " document(s)\n";

    server.RemoveDocument(5);
    std::cout << "After RemoveDocument(5), index size: " << server.GetDocuments().size() << '\n';
    return 0;
}
