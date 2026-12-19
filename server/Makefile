config:
	cmake -B build -S . -DCMAKE_CXX_COMPILER=clang++
	scan-build --use-c++=clang++ cmake -B build-scan -S .

check: config
	clang-tidy -p build $(wildcard src/*.cpp)
	cppcheck --project=build/compile_commands.json --file-filter=src/* --enable=all --suppress=missingIncludeSystem --check-level=exhaustive --error-exitcode=1
	scan-build --use-c++=clang++ cmake --build build-scan

build: check
	cmake --build build

memcheck: build
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/derco-server $(ARGS)

massif: build
	valgrind --tool=massif ./bin/derco-server $(ARGS)
	ms_print massif.out.* > massif.txt

clean:
	rm -rf build
	rm -rf build-scan
	rm -rf bin

format:
	clang-format -i $(addprefix src/,$(shell ls src)) $(addprefix include/,$(shell ls include))

