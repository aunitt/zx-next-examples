# Loaded after the example's Makefile by the root collect target.
.PHONY: collect-program
collect-program:
	@test -f "$(OUTPUT).nex" && test -s "$(OUTPUT).nex" || \
		{ echo "Missing or empty program $(OUTPUT).nex" >&2; exit 1; }
	@test ! -e "../../build/programs/$(notdir $(OUTPUT)).nex" || \
		{ echo "Duplicate program $(notdir $(OUTPUT)).nex" >&2; exit 1; }
	cp "$(OUTPUT).nex" ../../build/programs/
