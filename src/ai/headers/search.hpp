#pragma once

#include <atomic>
#include <string>
#include "../../fundamentals/headers/types.hpp"

namespace Search {



SearchResult think(Position &pos, const SearchLimits &limits, const std::atomic<bool> &stop);

void setHashSize(int megabytes); 
void clear();                    


void send(const std::string &line);

} 
