#include "UsersLoader.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#define MIN_RATE 1.0
#define MAX_RATE 10.0

std::vector<User> UsersLoader::create_users(const std::string& users_file_path, std::unique_ptr<RecommendationSystem> rs) {
    std::ifstream file(users_file_path);
    if (!file.is_open()) {
        throw std::runtime_error("Error: Could not open users file.");
    }
    std::shared_ptr<RecommendationSystem> shared_rs = std::move(rs);
    std::vector<User> users;
    std::string line;

    if (!std::getline(file, line)) {
        return users;
    }
    std::istringstream iss(line);
    std::vector<sp_movie> movies;
    std::string movie_info;

    while (iss >> movie_info) {
        size_t dash_pos = movie_info.find_last_of('-');
        if (dash_pos == std::string::npos) throw std::invalid_argument("Error: Invalid movie format.");
        std::string name = movie_info.substr(0, dash_pos);
        int year = std::stoi(movie_info.substr(dash_pos + 1));
        sp_movie m = shared_rs->get_movie(name, year);
        movies.push_back(m);
    }
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::istringstream user_iss(line);
        std::string user_name;
        user_iss >> user_name;
        rank_map rankings(0, sp_movie_hash, sp_movie_equal);
        std::string rate_str;
        int movie_idx = 0;

        while (user_iss >> rate_str) {
            if (rate_str != "NA") {
                double rate = std::stod(rate_str);
                if (rate < MIN_RATE || rate > MAX_RATE) {
                    throw std::invalid_argument("Error: Rate value must be between 1 and 10.");
                }
                rankings[movies[movie_idx]] = rate;
            }
            movie_idx++;
        }
        users.push_back(User(user_name, rankings, shared_rs));
    }
    return users;
}