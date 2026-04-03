
SRC_DIR := src
SCRIPTS := $(wildcard $(SRC_DIR)/*.sh)

# Default: Run all scripts
run: chmod run_scripts
chmod:
chmod +x $(SCRIPTS)
@echo "Permissions set"

run_scripts:
@for script in $(SCRIPTS); do \
	echo "Running Script"; \
	$$script; \
done

one:
chmod +x $(SRC_DIR)