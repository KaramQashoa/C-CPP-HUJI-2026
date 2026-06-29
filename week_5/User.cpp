#include "User.h"
#include "RecommendationSystem.h"


User::User(const std::string& name, const rank_map& rankings, std::shared_ptr<RecommendationSystem> rs)
    : name(name), rankings(rankings), rs(rs) {}

std::string User::get_name() const {
    return name;
}

const rank_map& User::get_rank() const {
    return rankings;
}

void User::add_movie_to_user(const std::string &name, int year, const std::vector<double> &features, double rate) {
    sp_movie movie = rs->add_movie_to_rs(name, year, features);
    rankings[movie] = rate;
}

sp_movie User::get_rs_recommendation_by_content() {
    return rs->recommend_by_content(*this);
}

sp_movie User::get_rs_recommendation_by_cf(int k) {
    return rs->recommend_by_cf(*this, k);
}

double User::get_rs_prediction_score_for_movie(const std::string& name, int year, int k) {
    sp_movie movie = rs->get_movie(name, year);
    return rs->predict_movie_score(*this, movie, k);
}

std::ostream& operator<<(std::ostream& os, const User& user) {
    os << "name: " << user.name << "\n";
    os << *(user.rs);
    os << "\n";
    return os;
}





