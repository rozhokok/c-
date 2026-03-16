#include "Container.h"

namespace myNamespace {
	Container::Container() {}

	Container::Container(int length, int width, int height, double maxV) {
		this->length = length;
		this->width = width;
		this->height = height;
		this->maxV = maxV;
	}

	int Container::add(Box box) {
		if (box.getVolume() > this->maxV) {
			throw new ContainerIllegalArgumentException();
		}
		this->boxes.push_back(box);
		return this->boxes.size() - 1;
	}

	Box Container::get(int i) const {
		return this->boxes[i];
	}

	Box Container::remove(int i) {
		Box res = this->boxes[i];
		for (int j = this->boxes.size() - 2; j >= i; j--) {
			this->boxes[j] = this->boxes[j + 1];
		}
		this->boxes.pop_back();
		return res;
	}

	int Container::numberOfBoxes() const { return this->boxes.size(); }

	double Container::totalWeight() const {
		double res = 0;
		for (auto& box : this->boxes) {
			res += box.getWeight();
		}
		return res;
	}

	int Container::totalValue() const {
		int res = 0;
		for (auto& box : this->boxes) {
			res += box.getWeight();
		}
		return res;
	}

	Box& Container::operator[](int i) {
		return this->boxes[i];
	}

	std::ostream& operator<<(std::ostream& os, const Container& container) {
		os << container.length << " " << container.width << " " << container.height << " " << container.maxV << " " << container.numberOfBoxes();
		for (auto& box : container.boxes) {
			os << " " << box;
		}
		return os;
	}
	std::istream& operator>>(std::istream& is, Container& container) {
		int n;
		is >> container.length >> container.width >> container.height >> container.maxV >> n;
		for (int i = 0; i < n; i++) {
			Box box;
			is >> box;
			container.add(box);
		}
		return is;
	}
}