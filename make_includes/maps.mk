$(maps_folder): $(target)
	mkdir -p $(maps_folder)
	$(scripts_folder)generate-maps.sh $(maps_folder)
	$(scripts_folder)generate-random-maps.sh $(maps_folder)
