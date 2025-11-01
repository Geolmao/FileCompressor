#pragma once

#include<unordered_map>
#include<vector>
#include<cstdint>

std::unordered_map<unsigned char,uint64_t> countFreq(const std::vector<unsigned char>& data);