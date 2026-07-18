CC = g++
SRC = image_maker.cpp
OUT = image_output
hellomake: $(SRC)
	@$(CC) $(SRC) -o $(OUT); \
	echo "Output file [$(OUT)] generated. Show image? [y/n]"; \
	read runfile; \
	if [ "$$runfile" = "y" ]; then \
		./$(OUT); \
		magick out.ppm out.jpg; \
		catimg out.jpg; \
	fi;


clean: 
	@rm -f $(OUT); \
	rm -rf out.ppm; \
	rm -rf out.jpg; \
	echo "$(OUT) and image files deleted.";
