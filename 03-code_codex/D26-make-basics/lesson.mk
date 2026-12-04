MESSAGE := HELLO

.PHONY: first show

first:
	@echo FIRST

show: first
	@echo $(MESSAGE)
