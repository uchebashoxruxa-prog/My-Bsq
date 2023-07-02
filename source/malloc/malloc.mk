malloc_c_folder := $(malloc_folder)c/
malloc_h_folder := $(malloc_folder)h/

malloc_c := $(wildcard $(malloc_c_folder)*.c)
malloc_h := $(wildcard $(malloc_h_folder)*.h)
malloc_o := $(patsubst $(malloc_c_folder)%.c, $(malloc_o_folder)%.o,\
         $(malloc_c))

$(malloc_o_folder):
	mkdir -p $@

$(malloc_o): $(malloc_o_folder)%.o: $(malloc_c_folder)%.c
	mkdir -p $(malloc_o_folder)
	$(compiler) $(warning_flags) -I$(malloc_h_folder) -c $< -o $@
