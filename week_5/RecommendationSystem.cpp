#include "RecommendationSystem.h"
#include "User.h"
#include <cmath>
#include <queue>
#include <stdexcept>

#define MIN_F 1.0
#define MAX_F 10.0
#define MAX_SIMILARITY (-2.0)
#define X 0.0

double RecommendationSystem::calculate_cosine_similarity(const std::vector<double>& v1, const std::vector<double>& v2) const {
    double dot_product = 0.0;
    double norm_v1 = 0.0;
    double norm_v2 = 0.0;
    for (size_t i = 0; i < v1.size(); ++i) {
        dot_product += v1[i] * v2[i];
        norm_v1 += v1[i] * v1[i];
        norm_v2 += v2[i] * v2[i];
    }
    if (norm_v1 == 0.0 || norm_v2 == 0.0) return 0.0;
    return dot_product / (std::sqrt(norm_v1) * std::sqrt(norm_v2));
}

sp_movie RecommendationSystem::add_movie_to_rs(const std::string& name, int year, const std::vector<double>& features) {
    for (double f : features) {
        if (f < MIN_F || f > MAX_F) {
            throw std::invalid_argument("Features must be between 1 and 10");
        }
    }
    sp_movie target = get_movie(name, year);
    if (target) {
        movies[target] = features;
        return target;
    }
    sp_movie new_movie = std::make_shared<Movie>(name, year);
    movies[new_movie] = features;
    return new_movie;
}

sp_movie RecommendationSystem::get_movie(const std::string& name, int year) const {
    sp_movie tmp = std::make_shared<Movie>(name, year);
    auto it = movies.find(tmp);
    if (it != movies.end()) {
        return it->first;
    }
    return nullptr;
}

sp_movie RecommendationSystem::recommend_by_content(const User& user_rankings) {
    const auto& ranks = user_rankings.get_rank();
    double sum = X;
    int count = 0;
    for (const auto& pair : ranks) {
        sum += pair.second;
        count++;
    }
    double avg = (count == 0) ? X : sum / count;

    size_t feature_size = 0;
    if (!movies.empty()) {
        feature_size = movies.begin()->second.size();
    }
    std::vector<double> pref_vector(feature_size, X);

    for (const auto& pair : ranks) {
        const auto& movie_ptr = pair.first;
        double r_normalized = pair.second - avg;
        const auto& feats = movies.at(movie_ptr);
        for (size_t i = 0; i < feature_size; ++i) {
            pref_vector[i] += r_normalized * feats[i];
        }
    }
    sp_movie best_movie = nullptr;
    double max_similarity = MAX_SIMILARITY;

    for (const auto& pair : movies) {
        const auto& movie_ptr = pair.first;
        if (ranks.find(movie_ptr) == ranks.end()) {
            double sim = calculate_cosine_similarity(pair.second, pref_vector);
            if (sim > max_similarity) {
                max_similarity = sim;
                best_movie = movie_ptr;
            }
        }
    }
    return best_movie;
}

double RecommendationSystem::predict_movie_score(const User& user_rankings, const sp_movie &movie, int k) {
    const auto& ranks = user_rankings.get_rank();
    const auto& target_feats = movies.at(movie);

    auto comp = [](const std::pair<double, sp_movie>& a, const std::pair<double, sp_movie>& b) {
        return a.first > b.first;
    };
    std::priority_queue<std::pair<double, sp_movie>, std::vector<std::pair<double, sp_movie>>, decltype(comp)> min_heap(comp);

    for (const auto& pair : ranks) {
        const auto& watched_movie = pair.first;
        double sim = calculate_cosine_similarity(movies.at(watched_movie), target_feats);
        min_heap.push({sim, watched_movie});
        if ((int)min_heap.size() > k) {
            min_heap.pop();
        }
    }

    double weighted_sum = 0.0;
    double similarity_sum = 0.0;
    while (!min_heap.empty()) {
        auto top = min_heap.top();
        min_heap.pop();
        double sim = top.first;
        double rating = ranks.at(top.second);
        weighted_sum += rating * sim;
        similarity_sum += sim;
    }

    if (similarity_sum == 0.0) return 0.0;
    return weighted_sum / similarity_sum;
}

sp_movie RecommendationSystem::recommend_by_cf(const User& user_rankings, int k) {
    const auto& ranks = user_rankings.get_rank();
    sp_movie best_movie = nullptr;
    double max_predicted_score = -1.0;

    for (const auto& pair : movies) {
        const auto& movie_ptr = pair.first;
        if (ranks.find(movie_ptr) == ranks.end()) {
            double score = predict_movie_score(user_rankings, movie_ptr, k);
            if (score > max_predicted_score) {
                max_predicted_score = score;
                best_movie = movie_ptr;
            }
        }
    }
    return best_movie;
}

std::ostream& operator<<(std::ostream& os, const RecommendationSystem& rs) {
    for (const auto& pair : rs.movies) {
        os << *(pair.first);
    }
    return os;
}

