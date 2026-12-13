config:
	cmake -B build -S .

check: config
	clang-tidy -p build --warnings-as-errors=* --checks=* $(wildcard src/*.cpp)

build: check
	cmake --build build

clean:
	rm -rf build
	rm -rf bin

format:
	clang-format -i $(addprefix src/,$(shell ls src)) $(addprefix include/,$(shell ls include))

