#include <iostream>
#include <string>
#include <memory>
#include <limits>
#include <cmath>
#include <vector>
#include <sstream>
#include "SVGDocumentBuilder.h"
#include "Rect.h"
#include "Circle.h"
#include "Line.h"
#include "Polyline.h"
#include "Path.h"
#include "Use.h"
#include "Group.h"
#include "Validator.h"

int readInt(const std::string& prompt, int minValue, int maxValue) {
    while (true) {
        std::cout << prompt;
        int value = 0;
        if (std::cin >> value) {
            if (value >= minValue && value <= maxValue) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            }
            std::cout << "Value must be between " << minValue << " and " << maxValue << ". Try again.\n";
        } else {
            std::cout << "Invalid integer input. Try again.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

double readDouble(const std::string& prompt, double minValue, double maxValue) {
    while (true) {
        std::cout << prompt;
        double value = 0.0;
        if (std::cin >> value) {
            if (value >= minValue && value <= maxValue) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            }
            std::cout << "Value must be between " << minValue << " and " << maxValue << ". Try again.\n";
        } else {
            std::cout << "Invalid floating point input. Try again.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

std::string readString(const std::string& prompt, bool allowEmpty = false) {
    while (true) {
        std::cout << prompt;
        std::string value = "";
        std::getline(std::cin, value);
        if (!value.empty() || allowEmpty) {
            return value;
        }
        std::cout << "Input cannot be empty. Try again.\n";
    }
}

std::string readColor(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string value = "";
        std::getline(std::cin, value);
        if (Validator::isValidColor(value)) {
            return value;
        }
        std::cout << "Invalid color format. Use HEX (#RGB, #RRGGBB) or named color (e.g. red, blue, none). Try again.\n";
    }
}

void handleTask1() {
    std::cout << "\n--- Task 1: Transformed Rectangle (Rect) ---\n";
    double canvasW = readDouble("Canvas width (px): ", 10.0, 10000.0);
    double canvasH = readDouble("Canvas height (px): ", 10.0, 10000.0);
    double vbMinX = readDouble("ViewBox min-x (px, default 0): ", -10000.0, 10000.0);
    double vbMinY = readDouble("ViewBox min-y (px, default 0): ", -10000.0, 10000.0);
    double vbW = readDouble("ViewBox width (px): ", 10.0, 10000.0);
    double vbH = readDouble("ViewBox height (px): ", 10.0, 10000.0);

    double cx = readDouble("Center X coordinate (cx): ", -10000.0, 10000.0);
    double cy = readDouble("Center Y coordinate (cy): ", -10000.0, 10000.0);
    double w = readDouble("Rectangle width (w): ", 1.0, 10000.0);
    double h = readDouble("Rectangle height (h): ", 1.0, 10000.0);
    double rx = readDouble("Corner radius rx (>=0): ", 0.0, 1000.0);
    double ry = readDouble("Corner radius ry (>=0): ", 0.0, 1000.0);
    double angle = readDouble("Rotation angle in degrees: ", -3600.0, 3600.0);

    std::string fill = readColor("Fill color: ");
    std::string stroke = readColor("Stroke color: ");
    double strokeW = readDouble("Stroke width: ", 0.0, 100.0);
    double opacity = readDouble("Opacity (0.0 - 1.0): ", 0.0, 1.0);

    std::string filename = readString("Output SVG filename: ");

    Rect rect = Rect::fromCenter(cx, cy, w, h, rx, ry);
    rect.setFill(fill);
    rect.setStroke(stroke);
    rect.setStrokeWidth(strokeW);
    rect.setOpacity(opacity);

    std::ostringstream transformSs;
    transformSs << "rotate(" << angle << ", " << cx << ", " << cy << ")";
    rect.setTransform(transformSs.str());

    SVGDocumentBuilder builder;
    builder.setCanvas(canvasW, canvasH)
           .setViewBox(vbMinX, vbMinY, vbW, vbH)
           .addElement(std::make_unique<Rect>(rect));

    SVGDocument doc = builder.build();
    if (doc.saveToFile(filename)) {
        std::cout << "[Success] File saved to " << filename << "\n";
    } else {
        std::cout << "[Error] Failed to write file " << filename << "\n";
    }
}

void handleTask2() {
    std::cout << "\n--- Task 2: Hierarchical Groups (Composite Pattern) ---\n";
    double canvasW = readDouble("Canvas width (px): ", 10.0, 10000.0);
    double canvasH = readDouble("Canvas height (px): ", 10.0, 10000.0);
    int nestingLevels = readInt("Nesting levels N (>= 2): ", 2, 20);
    double scaleStep = readDouble("Scale factor per level (e.g. 0.8): ", 0.1, 1.5);
    double shiftStep = readDouble("Shift step per level (e.g. 20.0): ", -500.0, 500.0);

    double mainDx = readDouble("Main group translate dx: ", -5000.0, 5000.0);
    double mainDy = readDouble("Main group translate dy: ", -5000.0, 5000.0);
    double mainAngle = readDouble("Main group rotation angle: ", -3600.0, 3600.0);

    std::string filename = readString("Output SVG filename: ");

    auto rootGroup = std::make_unique<Group>();
    std::ostringstream rootTrans;
    rootTrans << "translate(" << mainDx << ", " << mainDy << ") rotate(" << mainAngle << ")";
    rootGroup->setTransform(rootTrans.str());

    Group* currentGroup = rootGroup.get();

    double baseSize = 200.0;
    for (int i = 0; i < nestingLevels; ++i) {
        double currentSize = baseSize * std::pow(scaleStep, static_cast<double>(i));
        auto r = std::make_unique<Rect>(-currentSize / 2.0, -currentSize / 2.0, currentSize, currentSize, 10.0, 10.0);
        r->setFill("none");
        r->setStroke(i % 2 == 0 ? "#2563eb" : "#dc2626");
        r->setStrokeWidth(2.0);
        r->setOpacity(1.0 - static_cast<double>(i) * 0.04);
        currentGroup->add(std::move(r));

        auto c = std::make_unique<Circle>(0.0, 0.0, currentSize / 3.0);
        c->setFill(i % 2 == 0 ? "#93c5fd" : "#fca5a5");
        c->setOpacity(0.35);
        currentGroup->add(std::move(c));

        if (i + 1 < nestingLevels) {
            auto nextGroup = std::make_unique<Group>();
            std::ostringstream childTrans;
            childTrans << "translate(" << shiftStep << ", " << shiftStep << ") rotate(15)";
            nextGroup->setTransform(childTrans.str());
            Group* nextGroupPtr = nextGroup.get();
            currentGroup->add(std::move(nextGroup));
            currentGroup = nextGroupPtr;
        }
    }

    SVGDocumentBuilder builder;
    builder.setCanvas(canvasW, canvasH)
           .setViewBox(0.0, 0.0, canvasW, canvasH)
           .addElement(std::move(rootGroup));

    SVGDocument doc = builder.build();
    if (doc.saveToFile(filename)) {
        std::cout << "[Success] File saved to " << filename << "\n";
    } else {
        std::cout << "[Error] Failed to write file " << filename << "\n";
    }
}

void handleTask3() {
    std::cout << "\n--- Task 3: Arbitrary Paths and Bezier Curves ---\n";
    double canvasW = readDouble("Canvas width (px): ", 10.0, 10000.0);
    double canvasH = readDouble("Canvas height (px): ", 10.0, 10000.0);

    double x0 = readDouble("Start point x0: ", -10000.0, 10000.0);
    double y0 = readDouble("Start point y0: ", -10000.0, 10000.0);

    double x1 = readDouble("Cubic control point 1 x1: ", -10000.0, 10000.0);
    double y1 = readDouble("Cubic control point 1 y1: ", -10000.0, 10000.0);
    double x2 = readDouble("Cubic control point 2 x2: ", -10000.0, 10000.0);
    double y2 = readDouble("Cubic control point 2 y2: ", -10000.0, 10000.0);
    double x3 = readDouble("Cubic end point x3: ", -10000.0, 10000.0);
    double y3 = readDouble("Cubic end point y3: ", -10000.0, 10000.0);

    int closeChoice = readInt("Close path with Z? (1 = yes, 0 = no): ", 0, 1);
    bool shouldClose = (closeChoice == 1);

    std::string strokeColor = readColor("Stroke color: ");
    double strokeW = readDouble("Stroke width: ", 0.1, 50.0);
    std::string fillColor = readColor("Fill color: ");

    std::string dashArray = readString("stroke-dasharray (e.g. 5,5 or leave empty): ", true);
    std::string lineCap = readString("stroke-linecap (round, square, butt or leave empty): ", true);
    std::string lineJoin = readString("stroke-linejoin (round, bevel, miter or leave empty): ", true);

    std::string filename = readString("Output SVG filename: ");

    Path path;
    path.moveTo(x0, y0);
    path.cubicTo(x1, y1, x2, y2, x3, y3);

    double qx1 = (x3 + x0) / 2.0;
    double qy1 = y3 + 80.0;
    double qx2 = x0;
    double qy2 = y0;
    path.quadTo(qx1, qy1, qx2, qy2);

    if (shouldClose) {
        path.closePath();
    }

    path.setStroke(strokeColor);
    path.setStrokeWidth(strokeW);
    path.setFill(fillColor);
    if (!dashArray.empty()) {
        path.setStrokeDashArray(dashArray);
    }
    if (!lineCap.empty()) {
        path.setStrokeLineCap(lineCap);
    }
    if (!lineJoin.empty()) {
        path.setStrokeLineJoin(lineJoin);
    }

    SVGDocumentBuilder builder;
    builder.setCanvas(canvasW, canvasH)
           .setViewBox(0.0, 0.0, canvasW, canvasH)
           .addElement(std::make_unique<Path>(path));

    SVGDocument doc = builder.build();
    if (doc.saveToFile(filename)) {
        std::cout << "[Success] File saved to " << filename << "\n";
    } else {
        std::cout << "[Error] Failed to write file " << filename << "\n";
    }
}


void handleVariant1() {
    std::cout << "\n--- Variant 1: Layered Linear Gradient and Bezier Composition ---\n";
    double canvasW = readDouble("Canvas width (px): ", 100.0, 10000.0);
    double canvasH = readDouble("Canvas height (px): ", 100.0, 10000.0);

    std::string gradientId = readString("Gradient ID (letters, digits, underscore): ");
    std::string direction = readString("Gradient direction (horizontal / vertical / diagonal): ");
    while (direction != "horizontal" && direction != "vertical" && direction != "diagonal") {
        std::cout << "Choose horizontal, vertical or diagonal.\n";
        direction = readString("Gradient direction: ");
    }

    int stopCount = readInt("Number of color stops (minimum 3): ", 3, 20);
    std::vector<double> offsets;
    std::vector<std::string> colors;
    for (int i = 0; i < stopCount; ++i) {
        double offset = readDouble("Stop " + std::to_string(i + 1) + " offset (0..1): ", 0.0, 1.0);
        while (i > 0 && offset <= offsets.back()) {
            std::cout << "Each offset must be greater than the previous one.\n";
            offset = readDouble("Enter a larger offset: ", 0.0, 1.0);
        }
        offsets.push_back(offset);
        colors.push_back(readColor("Stop " + std::to_string(i + 1) + " color: "));
    }

    std::cout << "Enter affine matrix values a b c d e f.\n";
    double a = readDouble("a: ", -10.0, 10.0);
    double b = readDouble("b: ", -10.0, 10.0);
    double c = readDouble("c: ", -10.0, 10.0);
    double d = readDouble("d: ", -10.0, 10.0);
    double e = readDouble("e: ", -5000.0, 5000.0);
    double f = readDouble("f: ", -5000.0, 5000.0);
    std::string filename = readString("Output SVG filename: ");

    std::ostringstream gradient;
    gradient << "<linearGradient id=\"" << gradientId << "\" ";
    if (direction == "horizontal") {
        gradient << "x1=\"0%\" y1=\"0%\" x2=\"100%\" y2=\"0%\">";
    } else if (direction == "vertical") {
        gradient << "x1=\"0%\" y1=\"0%\" x2=\"0%\" y2=\"100%\">";
    } else {
        gradient << "x1=\"0%\" y1=\"0%\" x2=\"100%\" y2=\"100%\">";
    }
    for (int i = 0; i < stopCount; ++i) {
        gradient << "<stop offset=\"" << offsets[i] << "\" stop-color=\""
                 << colors[i] << "\" stop-opacity=\"1\"/>";
    }
    gradient << "</linearGradient>";

    std::ostringstream matrix;
    matrix << "matrix(" << a << ", " << b << ", " << c << ", "
           << d << ", " << e << ", " << f << ")";

    // Four closed Bezier contours form one layered ornamental composition.
    auto composition = std::make_unique<Group>();
    composition->setId("gradient_composition");
    composition->setTransform(matrix.str());

    Path outer;
    outer.moveTo(400, 70).cubicTo(520, 80, 650, 190, 620, 300)
         .cubicTo(590, 420, 470, 520, 400, 530)
         .cubicTo(300, 510, 170, 420, 180, 300)
         .cubicTo(190, 180, 290, 80, 400, 70).closePath();
    outer.setFill("url(#" + gradientId + ")");
    outer.setStroke("#172554"); outer.setStrokeWidth(4);
    composition->add(std::make_unique<Path>(outer));

    Path left;
    left.moveTo(400, 120).cubicTo(320, 70, 220, 130, 230, 250)
        .cubicTo(240, 340, 330, 390, 400, 300)
        .cubicTo(340, 260, 340, 190, 400, 120).closePath();
    left.setFill("url(#" + gradientId + ")"); left.setOpacity(0.82);
    left.setStroke("#1e3a8a"); left.setStrokeWidth(2.5);
    composition->add(std::make_unique<Path>(left));

    Path right;
    right.moveTo(400, 120).cubicTo(480, 70, 580, 130, 570, 250)
         .cubicTo(560, 340, 470, 390, 400, 300)
         .cubicTo(460, 260, 460, 190, 400, 120).closePath();
    right.setFill("url(#" + gradientId + ")"); right.setOpacity(0.78);
    right.setStroke("#1e3a8a"); right.setStrokeWidth(2.5);
    composition->add(std::make_unique<Path>(right));

    Path center;
    center.moveTo(400, 205).cubicTo(490, 260, 490, 350, 400, 410)
          .cubicTo(310, 350, 310, 260, 400, 205).closePath();
    center.setFill("url(#" + gradientId + ")"); center.setOpacity(0.95);
    center.setStroke("#0f172a"); center.setStrokeWidth(3);
    composition->add(std::make_unique<Path>(center));

    SVGDocumentBuilder builder;
    builder.setCanvas(canvasW, canvasH)
           .setViewBox(0.0, 0.0, canvasW, canvasH)
           .addDef(gradient.str())
           .addElement(std::move(composition));

    SVGDocument doc = builder.build();
    if (doc.saveToFile(filename)) {
        std::cout << "[Success] Variant 1 composition saved to " << filename << "\n";
    } else {
        std::cout << "[Error] Failed to write file " << filename << "\n";
    }
}

int main() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=== SVG Vector Graphics Generator (C++17) ===\n";
        std::cout << "1. Transformed Rectangle (Rect)\n";
        std::cout << "2. Hierarchical Nested Groups (Composite Pattern)\n";
        std::cout << "3. Curved Path Generation (Path with Bezier)\n";
        std::cout << "4. Variant 1: Linear Gradient and Bezier Curves\n";
        std::cout << "0. Exit\n";

        choice = readInt("Select menu option: ", 0, 4);

        switch (choice) {
            case 1:
                handleTask1();
                break;
            case 2:
                handleTask2();
                break;
            case 3:
                handleTask3();
                break;
            case 4:
                handleVariant1();
                break;
            case 0:
                std::cout << "Exiting program. Goodbye!\n";
                break;
            default:
                break;
        }
    }
    return 0;
}
