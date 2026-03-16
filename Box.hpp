#pragma once
#include <iostream>

namespace myNamespace {

    class Box {
    private:
        int length;
        int width;
        int height;
        double weight;
        int value;
    public:
        int getLength() const;
        int getWidth() const;
        int getHeight() const;
        double getWeight() const;
        int getValue() const;

        void setLength(int);
        void setWidth(int);
        void setHeight(int);
        void setWeight(double);
        void setValue(int);

        int getVolume() const;

        Box(int length, int width, int height, double weight, int value);
        Box();

        bool operator == (const Box& box) const;
        bool operator != (const Box& box) const;

        friend std::ostream& operator << (std::ostream& os, const Box& box);
        friend std::istream& operator >> (std::istream& is, Box& box);
    };


    int valueArreyBox(Box* boxes, int len);

    bool sumSizeLessValue(Box* boxes, int len, int val);

    double maxWeightSpecificBoxes(Box* boxes, int len, int maxV);

    bool doesTheBoxFit(Box box1, Box box2);

    bool boxInTheBox(Box* boxes, int len);

}
