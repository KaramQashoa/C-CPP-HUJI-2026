#ifndef USERFACTORY_H
#define USERFACTORY_H



#include "User.h"
#include "RecommendationSystem.h"
#include <vector>
#include <string>
#include <memory>


class UsersLoader {

private:
    UsersLoader() = delete;

public:
    static std::vector<User> create_users(const std::string& users_file_path, std::unique_ptr<RecommendationSystem> rs);

};

#endif //USERFACTORY_H
