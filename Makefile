make_includes := ./make_includes/

include $(make_includes)folders.mk
include $(make_includes)variables.mk

.DELETE_ON_ERROR:

all: $(target)

include $(lib_folder)lib.mk
include $(malloc_folder)malloc.mk
include $(bsq_folder)bsq.mk

objects := $(bsq_o_folder) $(bsq_o) $(lib_o_folder) $(lib_o)\
           $(malloc_o_folder) $(malloc_o)


$(target): $(objects)
	$(compiler) $(warning_flags) -o $(target) $(bsq_o) $(lib_o) $(malloc_o) -lm

include $(make_includes)debugging.mk

clean:
	rm -rf $(bsq_o)

fclean: clean
	rm -rf $(target) $(objects_folder)

re: fclean all

.PHONY: all clean fclean re $(debug_phony)
