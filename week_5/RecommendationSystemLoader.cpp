#include "RecommendationSystemLoader.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

#define MIN_FEATURE 1.0
#define MAX_FEATURE 10.0

std::unique_ptr<RecommendationSystem> RecommendationSystemLoader::create_rs_from_movies(const std::string& movies_file_path) {
    std::ifstream file(movies_file_path);
    if (!file.is_open()) {
        throw std::runtime_error("Error: Could not open movies file.");
    }
    auto rs = std::make_unique<RecommendationSystem>();
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string movie_info;
        iss >> movie_info;

        size_t dash_pos = movie_info.find_last_of('-');
        if (dash_pos == std::string::npos) {
            throw std::invalid_argument("Error: Invalid movie format in file.");
        }

        std::string name = movie_info.substr(0, dash_pos);
        int year = std::stoi(movie_info.substr(dash_pos + 1));

        std::vector<double> features;
        double feature;
        while (iss >> feature) {
            if (feature < MIN_FEATURE || feature > MAX_FEATURE) {
                throw std::invalid_argument("Error: Feature value must be between 1 and 10.");
            }
            features.push_back(feature);
        }

        rs->add_movie_to_rs(name, year, features);
    }

    return rs;
}




