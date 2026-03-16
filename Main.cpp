#include <iostream>
#include "Box.hpp"
#include "Container.h"

using namespace myNamespace;

int main() {
	std::setlocale(LC_ALL, "Russian");

	Box box1, box2;

	std::cout << "Введите параметры коробки(длина, ширина, высота, масса, стоимость): ";
	std::cin >> box1;
	std::cout << std::endl;

	std::cout << "Вот ваша коробка: " << box1 << std::endl;

	std::cout << "Введите параметры второй коробки(длина, ширина, высота, масса, стоимость) для праверки на равенство с первой: ";
	std::cin >> box2;
	std::cout << std::endl;

	if (box1 == box2) {
		std::cout << "Коробки равны" << std::endl;
	} else {
		std::cout << "Коробки не равны" << std::endl;
	}

	int len;
	std::cout << "Создайте массив коробок. Введите длину массива: ";
	std::cin >> len;
	std::cout << std::endl;

	Box* boxes = new Box[len];

	std::cout << "Введите " << len << " коробок: " << std::endl;
	for (int i = 0; i < len; i++) {
		std::cout << i << "). ";
		std::cin >> boxes[i];
	}

	std::cout << "Сумма цен ваших коробое в копейках: " << valueArreyBox(boxes, len) << std::endl;

	std::cout << "Введите ограничение на сумму длинн, ширины и высоты для коробок: ";
	int limit;
	std::cin >> limit;
	std::cout << std::endl;

	if(sumSizeLessValue(boxes, len, limit)) {
		std::cout << "Коробки подходят по размеру" << std::endl;
	} else {
		std::cout << "Коробки не подходят по размеру" << std::endl;
	}

	std::cout << "Введите ограничение на обем коробок";
	int maxV;
	std::cin >> maxV;
	std::cout << std::endl;

	std::cout << "Максимальный вес коробки объём которой не больше maxV " << maxWeightSpecificBoxes(boxes, len, maxV) << std::endl;

	if (boxInTheBox(boxes, len)) {
		std::cout << "Коробки можно сложить друг в друга" << std::endl;
	} else {
		std::cout << "Коробки нельзя сложить друг в друга" << std::endl;
	}

	Container container;
	std::cout << "Введите (длину, ширину, высоту и максимальный объём) коробок в контейнере, кол-во коробок и коробки по очереди:" << std::endl;
	try {
		std::cin >> container;
	} catch (ContainerIllegalArgumentException e) {
		std::cout << "Коробки введены не правильно" << std::endl;
		return;
	}
	std::cout << std::endl;

	std::cout << "В контейнере " << container.numberOfBoxes() << " коробок" << std::endl;
	std::cout << "Суммарным весом " << container.totalWeight() << " и суммарной ценностью " << container.totalValue() << std::endl;
	return 0;
}