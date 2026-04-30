all: makefiles
	cd src && make

clean:
	cd src && make clean
	rm -f src/Makefile

makefiles:
	cd src && opp_makemake -f --deep \
	-I../paho-install/include \
	-L../paho-install/lib \
	-lpaho-mqtt3c
