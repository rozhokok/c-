#include "Box.hpp"
#include <algorithm>

using namespace myNamespace;

Box::Box(int length, int width, int height, double weight, int value) {
    this->length = length;
    this->width = width;
    this->height = height;
    this->weight = weight;
    this->value = value;
}

Box::Box() {
    this->length = 0;
    this->width = 0;
    this->height = 0;
    this->weight = 0;
    this->value = 0;
}

bool Box::operator == (const Box& box) const {
    return  length == box.length &&
            width == box.width &&
            height == box.height &&
            weight == box.weight &&
            value == box.value;
}

bool Box::operator != (const Box &box) const {
    return  length != box.length ||
            width != box.width ||
            height != box.height ||
            weight != box.weight ||
            value != box.value;
}


std::ostream& operator << (std::ostream &os, const Box &box) {
    return  os << box.length << " " << box.width
            << " " << box.height << " "
            << box.weight << " " << box.value;
}

std::istream& operator >> (std::istream &is, Box &box) {
    is >> box.length >> box.width >> box.height >> box.weight >> box.value;
    return is;
}

int Box::getVolume() const {
    return this->length * this->width * this->height;
}

int valueArreyBox(Box* boxes, int len) {
    int sum = 0;
    for (int i = 0; i < len; i++) {
        sum += boxes[i].getValue();
    }
    return sum;
}

bool sumSizeLessValue(Box* boxes, int len, int val) {
    int sumSize = 0;
    for (int i = 0; i < len; i++) {
        sumSize = boxes[i].getLength() + boxes[i].getWidth() + boxes[i].getHeight();
    }
    return sumSize <= val;
}

double maxWeightSpecificBoxes(Box* boxes, int len, int maxV) {
    double max = 0;
    for (int i = 0; i < len; i++) {
        if (boxes[i].getVolume() <= maxV && 
            boxes[i].getWeight() > max) {
                max = boxes[i].getWeight();
        }
    }
    return max;
}

bool doesTheBoxFit(Box box1, Box box2) {
    return  box1.getHeight() < box2.getHeight() &&
            box1.getLength() < box2.getLength() &&
            box1.getWidth() < box2.getWidth();
}

bool boxInTheBox(Box* boxes, int len) {
    std::sort(boxes, &(boxes[len]), doesTheBoxFit);
    int res = 0;
    for (int i = 0; i < len; i++) {
        if (!doesTheBoxFit(boxes[i], boxes[i + 1])) {
            return false;
        } 
    }
    return true;
}

int Box::getLength() const { return this->length; }
int Box::getWidth() const { return this->width; }
int Box::getHeight() const { return this->height; }
double Box::getWeight() const { return this->weight; }
int Box::getValue() const { return this->value; }

void Box::setLength(int length) { this->length = length; }
void Box::setWidth(int width) { this->width = width; }
void Box::setHeight(int height) { this->height = height; }
void Box::setWeight(double weight) { this->weight = weight; }
void Box::setValue(int value) { this->value = value; }