.PHONY: build test clean format tidy
build:
	cmake -S . -B build && cmake --build build
test: build
	ctest --test-dir build --output-on-failure
clean:
	rm -rf build
format:
	clang-format -i include/libspot32/*/*.h include/libspot32/*.h src/*/*.c tools/*.c tests/*.c
tidy:
	clang-tidy src/*/*.c tools/*.c -- -Iinclude
