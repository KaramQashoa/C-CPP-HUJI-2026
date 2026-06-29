#ifndef RECOMMENDATIONSYSTEM_H
#define RECOMMENDATIONSYSTEM_H

#include <map>
#include <vector>
#include <string>
#include <memory>
#include <iostream>
#include "Movie.h"

class User;

struct MoviePtrComp {
    bool operator()(const sp_movie& lhs, const sp_movie& rhs) const {
        if (!lhs || !rhs) return lhs < rhs;
        return *lhs < *rhs;
    }
};

class RecommendationSystem
{
private:
    std::map<sp_movie, std::vector<double>, MoviePtrComp> movies;

    double calculate_cosine_similarity(const std::vector<double>& v1, const std::vector<double>& v2) const;

public:
    RecommendationSystem() = default;

    sp_movie add_movie_to_rs(const std::string& name, int year, const std::vector<double>& features);

    sp_movie get_movie(const std::string& name, int year) const;

    sp_movie recommend_by_content(const User& user_rankings);

    double predict_movie_score(const User& user_rankings, const sp_movie &movie, int k);

    sp_movie recommend_by_cf(const User& user_rankings, int k);

    friend std::ostream& operator<<(std::ostream& os, const RecommendationSystem& rs);

};

#endif // RECOMMENDATIONSYSTEM_H









