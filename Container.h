#pragma once

#include <vector>
#include "Box.hpp"

namespace myNamespace {

	class ContainerIllegalArgumentException {};

	class Container {
	private:
		std::vector<Box> boxes;
		int length;
		int width;
		int height;
		double maxV;
	public:
		Container();
		Container(int length, int width, int height, double maxV);

		int add(Box);
		Box get(int) const;
		Box remove(int);

		int numberOfBoxes() const;
		double totalWeight() const;
		int totalValue() const;

		Box& operator[](int);

		friend std::ostream& operator << (std::ostream& os, const Container& box);
		friend std::istream& operator >> (std::istream& is, Container& box);
	};
}