#include "qrcodegen/qrcodegen.hpp"
#include <sstream>
#include <iostream>

namespace qrcodegen {

const int MAX_SIZE[4][40] = {
    {17, 32, 53, 78, 106, 134, 154, 192, 230, 271
    , 321, 367, 425, 458, 520, 586, 644, 718, 792, 858
    , 929, 1003, 1091, 1171, 1273, 1367, 1465, 1528, 1628, 1732
    , 1840, 1952, 2068, 2188, 2303, 2431, 2563, 2699, 2809, 2953},
    {14, 26, 42, 62, 84, 106, 122, 152, 180, 213
    , 251, 287, 331, 362, 412, 450, 504, 560, 624, 666
    , 711, 779, 857, 911, 997, 1059, 1125, 1190, 1264, 1370
    , 1452, 1538, 1628, 1722, 1809, 1911, 1989, 2099, 2213, 2331},
    {11, 20, 32, 46, 60, 74, 86, 108, 130, 151
    , 177, 203, 241, 258, 292, 322, 364, 394, 442, 482
    , 509, 565, 611, 661, 715, 751, 805, 868, 908, 982
    , 1030, 1112, 1168, 1228, 1283, 1351, 1423, 1499, 1579, 1663},
    {7, 14, 24, 34, 44, 58, 64, 84, 98, 119
    , 137, 155, 177, 194, 220, 250, 280, 310, 338, 382
    , 403, 439, 461, 511, 535, 593, 625, 658, 698, 742
    , 790, 842, 898, 958, 983, 1051, 1093, 1139, 1219, 1273}
};

std::string toSvgString(const QrCode &qr, int border) {
	if (border < 0)
		throw std::domain_error("Border must be non-negative");
	if (border > INT_MAX / 2 || border * 2 > INT_MAX - qr.getSize())
		throw std::overflow_error("Border too large");
	
	std::ostringstream sb;
	sb << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
	sb << "<!DOCTYPE svg PUBLIC \"-//W3C//DTD SVG 1.1//EN\" \"http://www.w3.org/Graphics/SVG/1.1/DTD/svg11.dtd\">\n";
	sb << "<svg xmlns=\"http://www.w3.org/2000/svg\" version=\"1.1\" viewBox=\"0 0 ";
	sb << (qr.getSize() + border * 2) << " " << (qr.getSize() + border * 2) << "\" stroke=\"none\">\n";
	sb << "\t<rect width=\"100%\" height=\"100%\" fill=\"#FFFFFF\"/>\n";
	sb << "\t<path d=\"";
	for (int y = 0; y < qr.getSize(); y++) {
		for (int x = 0; x < qr.getSize(); x++) {
			if (qr.getModule(x, y)) {
				if (x != 0 || y != 0)
					sb << " ";
				sb << "M" << (x + border) << "," << (y + border) << "h1v1h-1z";
			}
		}
	}
	sb << "\" fill=\"#000000\"/>\n";
	sb << "</svg>\n";
	return sb.str();
}


// Prints the given QrCode object to the console.
void printQr(const QrCode &qr) {
	int border = 4;
	for (int y = -border; y < qr.getSize() + border; y++) {
		for (int x = -border; x < qr.getSize() + border; x++) {
			std::cout << (qr.getModule(x, y) ? "##" : "  ");
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
}

}