config:
	cmake -B build -S .
	scan-build cmake -B build-scan -S .

check: config
	clang-tidy -p build $(wildcard src/*.cpp)
	cppcheck --project=build/compile_commands.json --file-filter=src/* --enable=all --suppress=missingIncludeSystem --error-exitcode=1
	scan-build cmake --build build-scan

build: check
	cmake --build build

memcheck: build
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/derco-client $(ARGS)

massif: build
	valgrind --tool=massif ./bin/derco-client $(ARGS)
	ms_print massif.out.* > massif.txt

clean:
	rm -rf build
	rm -rf bin

format:
	clang-format -i $(addprefix src/,$(shell ls src)) $(addprefix include/,$(shell ls include))

