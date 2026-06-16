/* ImageHeaderResolver - Copyright (c) 2025 saltymilk-ini
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include "ImageHeader.hpp"
#include <iostream>
#include <string>
#include <chrono>

void printInfo(const Image_Header *info, long long span)
{
	std::cout << 
		"format      :" << info->format() << '\n' <<
		"file size   :" << info->file_size() << '\n' <<
		"width       :" << info->width() << '\n' <<
		"height      :" << info->height() << '\n' <<
		"color depth :" << info->color_depth() << '\n' <<
		"channels    :" << info->channels() << '\n' <<
		"time cost   :" << span << "us" << std::endl;
}

int main(int argc, char *argv[])
{
	if (argc == 2)
	{
		auto start = std::chrono::high_resolution_clock::now();

		std::shared_ptr<Image_Header> info = Image_Header::read_image(argv[1]);

		if (info == nullptr)
		{
			std::cout << "file \'" << argv[1] << "\' : failed to resolve.\n";

			return 1;
		}	

		auto end = std::chrono::high_resolution_clock::now();

		auto span = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

		printInfo(info.get(), span.count());
	}
	else if (argc == 1)
	{
		std::string console_input;

		while (1)
		{
			std::cout << "input file path to resolve, or q to quit.\n";

			std::cin >> console_input;

			if (console_input == "q")
				break;

			auto start = std::chrono::high_resolution_clock::now();

			std::shared_ptr<Image_Header> info = Image_Header::read_image(console_input);

			if (info == nullptr)
			{
				std::cout << "file \'" << console_input << "\' : failed to resolve.\n";

				continue;
			}

			auto end = std::chrono::high_resolution_clock::now();

			auto span = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

			printInfo(info.get(), span.count());
		}
	}

	return 0;
}