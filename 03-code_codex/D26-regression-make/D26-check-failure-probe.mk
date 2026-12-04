.PHONY: check

check: $(TEST_EXE)
	"$(TEST_EXE)" 0
	"$(TEST_EXE)" 99
	"$(TEST_EXE)" 2
