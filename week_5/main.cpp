#include "RecommendationSystemLoader.h"
#include "UsersLoader.h"
#include "User.h"
#include "Movie.h"
#include <iostream>
#include <vector>

#define USERS_LIST_PATH "UserLoader_input.txt"
#define RS_LIST_PATH "RecommendationSystemLoader_input.txt"

int main() {
    auto rs = RecommendationSystemLoader::create_rs_from_movies(RS_LIST_PATH);

    rs->add_movie_to_rs("Batman", 2002, {2.0, 6.0, 4.0, 8.0});

    std::vector<User> users = UsersLoader::create_users(USERS_LIST_PATH, std::move(rs));

    if (users.size() >= 2) {
        users[0].add_movie_to_user("Twilight", 2008, {3.0, 4.0, 5.0, 6.0}, 4.0);

        sp_movie r_movie_1 = users[0].get_rs_recommendation_by_content();
        sp_movie r_movie_2 = users[1].get_rs_recommendation_by_cf(3);

        if (r_movie_1) std::cout << "Recommendation by content: " << *r_movie_1;
        if (r_movie_2) std::cout << "Recommendation by collaborative filtering: " << *r_movie_2;
    } else {
        std::cout << "Error: Not enough users loaded from the file.\n";
    }

    return 0;
}