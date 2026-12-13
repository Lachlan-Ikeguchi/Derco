config:
	cd server && make config
	cd client && make config

check: config
	cd server && make check
	cd client && make check

build: check
	cd server && make build
	cd client && make build

clean:
	cd server && make clean
	cd client && make clean

format:
	cd server && make format
	cd client && make format
