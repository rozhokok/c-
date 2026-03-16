#include <iostream>
#include "Box.hpp"
#include "Container.h"

using namespace myNamespace;

int main() {
	Box box1, box2;

	std::cout << "Введите параметры коробки(длина, ширина, высота, масса, стоимость): ";
	std::cin >> box1;

	std::cout << "Вот ваша коробка: " << box1;

	std::cout << "Введите параметры второй коробки(длина, ширина, высота, масса, стоимость) для праверки на равенство с первой: ";
	std::cin >> box2;

	if (box1 == box2) {
		std::cout << "Коробки равны";
	} else {
		std::cout << "Коробки не равны";
	}

	int len;
	std::cout << "Создайте массив коробок. Введите длину массива: ";
	std::cin >> len;
	
	Box* boxes = new Box[len];

	std::cout << "Введите " << len << " коробок: " << std::endl;
	for (int i = 0; i < len; i++) {
		std::cout << i << "). ";
		std::cin >> boxes[i];
	}

	std::cout << "Сумма цен ваших коробое в копейках: " << valueArreyBox(boxes, len);

	std::cout << "Введите ограничение на сумму длинн, ширины и высоты для коробок: ";
	int limit;
	std::cin >> limit;

	if(sumSizeLessValue(boxes, len, limit)) {
		std::cout << "Коробки подходят по размеру";
	} else {
		std::cout << "Коробки не подходят по размеру";
	}

	std::cout << "Введите ограничение на обем коробок";
	int maxV;
	std::cin >> maxV;

	std::cout << "Максимальный вес коробки объём которой не больше maxV " << maxWeightSpecificBoxes(boxes, len, maxV);

	if (boxInTheBox(boxes, len)) {
		std::cout << "Коробки можно сложить друг в друга";
	} else {
		std::cout << "Коробки нельзя сложить друг в друга";
	}

	Container container;
	std::cout << "Введите (длину, ширину, высоту и максимальный объём) коробок в контейнере:" << std::endl;
	std::cin >> container;

	std::cout << "Сколько коробок надо? ";
	int n;
	std::cin >> n;
	std::cout << "Введите значения для коробок:" << std::endl;
	for (int i = 0; i < n; i++) {
		Box box;
		std::cout << i << "). ";
		std::cin >> box;
		try {
			int idx = container.add(box);
			std::cout << "Успешно добавили коробку по индексу " << idx << std::endl;
		} catch (ContainerIllegalArgumentException e) {
			std::cout << "Значения не подходят" << std::endl;
			i--;
		}
	}

	std::cout << "В контейнере " << container.numberOfBoxes() << " коробок" << std::endl;
	std::cout << "Суммарным весом " << container.totalWeight() << " и суммарной ценностью " << container.totalValue() << std::endl;
	return 0;
}