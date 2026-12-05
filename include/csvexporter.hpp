#ifndef CSV_EXPORTER_HPP
#define CSV_EXPORTER_HPP

#include <chrono>
#include <cstdint>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <locale>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>

/* -- PARA USO DO CSVEXPORTER -- comentário explicativo (apagar antes da entrega final)
Para utilizar o CSVExporter, você precisa incluir este arquivo de cabeçalho e criar uma instância da classe CSVExporter, 
passando o caminho do arquivo CSV como argumento.

    Ao final da execução, preenche o registro:

RegistroExecucao reg_reativo;
reg_reativo.instancia = caminho_instancia;
reg_reativo.algoritmo = "GRASP_Reativo";
reg_reativo.melhor_alpha = melhor_alpha_encontrado;
reg_reativo.iteracoes = max_iteracoes;
reg_reativo.tamanho_bloco = tamanho_bloco;
reg_reativo.semente = semente;
reg_reativo.tempo_segundos = tempo_decorrido;
reg_reativo.melhor_solucao = melhor_custo;
reg_reativo.media_solucoes = soma_custos / static_cast<double>(max_iteracoes);

    E chame a função registrar() para salvar os dados no arquivo CSV:

exporter.registrar(reg_reativo);

*/

struct RegistroExecucao {
    std::string instancia;
    std::string algoritmo;
    std::optional<double> alpha = std::nullopt;
    std::optional<double> melhor_alpha = std::nullopt;
    std::optional<int> iteracoes = std::nullopt;
    std::optional<int> tamanho_bloco = std::nullopt;
    std::optional<uint64_t> semente = std::nullopt;
    double tempo_segundos = 0.0;
    int melhor_solucao = 0;
    std::optional<double> media_solucoes = std::nullopt;
};

class CSVExporter {
private:
    std::string caminho_arquivo_;

    static std::string obterDataHoraAtual() {
        auto agora = std::chrono::system_clock::now();
        std::time_t tempo_c = std::chrono::system_clock::to_time_t(agora);
        std::tm tm_local{};
#ifdef _WIN32
        localtime_s(&tm_local, &tempo_c);
#else
        localtime_r(&tempo_c, &tm_local);
#endif
        std::ostringstream oss;
        oss << std::put_time(&tm_local, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }

public:
    explicit CSVExporter(std::string caminho_arquivo)
        : caminho_arquivo_(std::move(caminho_arquivo)) {}

    void registrar(const RegistroExecucao& reg) const {
        namespace fs = std::filesystem;

        fs::path caminho(caminho_arquivo_);
        if (caminho.has_parent_path() && !fs::exists(caminho.parent_path())) {
            fs::create_directories(caminho.parent_path());
        }

        bool escrever_cabecalho = !fs::exists(caminho) || fs::file_size(caminho) == 0;

        std::ofstream arquivo(caminho_arquivo_, std::ios::app);
        if (!arquivo.is_open()) {
            throw std::runtime_error("Erro ao abrir arquivo CSV: " + caminho_arquivo_);
        }

        arquivo.imbue(std::locale::classic());

        if (escrever_cabecalho) {
            arquivo << "data_hora,instancia,algoritmo,alpha,melhor_alpha,iteracoes,"
                       "tamanho_bloco,semente,tempo_segundos,melhor_solucao,media_solucoes\n";
        }

        std::string nome_instancia = fs::path(reg.instancia).filename().string();

        arquivo << obterDataHoraAtual() << ','
                << nome_instancia << ','
                << reg.algoritmo << ',';

        if (reg.alpha.has_value()) {
            arquivo << std::fixed << std::setprecision(4) << reg.alpha.value();
        }
        arquivo << ',';

        if (reg.melhor_alpha.has_value()) {
            arquivo << std::fixed << std::setprecision(4) << reg.melhor_alpha.value();
        }
        arquivo << ',';

        if (reg.iteracoes.has_value()) {
            arquivo << reg.iteracoes.value();
        }
        arquivo << ',';

        if (reg.tamanho_bloco.has_value()) {
            arquivo << reg.tamanho_bloco.value();
        }
        arquivo << ',';

        if (reg.semente.has_value()) {
            arquivo << reg.semente.value();
        }
        arquivo << ',';

        arquivo << std::fixed << std::setprecision(6) << reg.tempo_segundos << ','
                << reg.melhor_solucao << ',';

        if (reg.media_solucoes.has_value()) {
            arquivo << std::fixed << std::setprecision(4) << reg.media_solucoes.value();
        }

        arquivo << '\n';
    }
};

#endif // CSV_EXPORTER_HPP