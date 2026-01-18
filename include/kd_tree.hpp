#pragma once

#include <map>
#include <vector>
#include <numeric>
#include <cmath>
#include <string>

namespace KDTree {
	double CalVariance(std::vector <double>& data_list) {
		int data_size = data_list.size();
		if (data_size <= 0) {
			return 0.0; 
		}

		double avg = std::accumulate(data_list.begin(), data_list.end(), 0.0) / data_size;
		double variance = 0.0;
		for (int i = 0; i < data_size; i++) {
			variance += std::pow(data_list[i] - avg, 2);
		}
		return variance / data_size;
	}

	// KDTree Ïà¹Ø
	struct KDTreeNode {
		std::vector<float> data;
		std::string extra_info;
	};

	class KDTree: public KDTreeNode {
	private:
		KDTreeNode& left;
		KDTreeNode& rihgt;

	public:
		
	};

}
