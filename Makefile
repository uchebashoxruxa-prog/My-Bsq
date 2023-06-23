make_includes := ./make_includes/

include $(make_includes)folders.mk
include $(make_includes)variables.mk

.DELETE_ON_ERROR:

all: $(target) $(maps_folder)

include $(bsq_folder)bsq.mk
include $(lib_folder)lib.mk

objects: $(bsq_o_folder) $(bsq_o) $(lib_o_folder) $(lib_o)

$(target): objects
	$(compiler) $(warning_flags) -o $(target) $(bsq_o) $(lib_o)

include $(make_includes)maps.mk
include $(make_includes)debugging.mk

clean:
	rm -rf $(bsq_o)

fclean: clean
	rm -rf $(target) $(objects_folder) $(maps_folder)

re: fclean all

.PHONY: all clean fclean re objects $(debug_phony)
