CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic
COMMAND = ../D22-command-pipeline
PARSER = ../shared-command
QUEUE = ../D21-queue-device
STATS = ../D22-statistics
CPPFLAGS = -I$(COMMAND) -I$(PARSER) -I$(QUEUE) -I$(STATS)

OBJECTS = test-main.o submit-command.o d12-command-kind.o D19-ring-queue.o \
          D20-device-step.o consume-all.o sample-stats.o collect-samples.o stats-equal.o

device-statistics-check.exe: $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $@

test-main.o: test-main.c stats-equal.h $(COMMAND)/submit-command.h $(PARSER)/d12-command-kind.h \
             $(QUEUE)/D19-ring-queue.h $(QUEUE)/D20-device-state.h \
             $(QUEUE)/queue-device-all.h $(STATS)/collect-samples.h \
             $(STATS)/sample-stats.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c test-main.c -o $@

submit-command.o: $(COMMAND)/submit-command.c $(COMMAND)/submit-command.h \
                  $(PARSER)/d12-command-kind.h $(QUEUE)/D19-ring-queue.h \
                  $(QUEUE)/D20-device-state.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $(COMMAND)/submit-command.c -o $@

d12-command-kind.o: $(PARSER)/d12-command-kind.c $(PARSER)/d12-command-kind.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $(PARSER)/d12-command-kind.c -o $@

D19-ring-queue.o: $(QUEUE)/D19-ring-queue.c $(QUEUE)/D19-ring-queue.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $(QUEUE)/D19-ring-queue.c -o $@

D20-device-step.o: $(QUEUE)/D20-device-step.c $(QUEUE)/D20-device-state.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $(QUEUE)/D20-device-step.c -o $@

consume-all.o: $(QUEUE)/consume-all.c $(QUEUE)/queue-device-all.h \
               $(QUEUE)/D19-ring-queue.h $(QUEUE)/D20-device-state.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $(QUEUE)/consume-all.c -o $@

sample-stats.o: $(STATS)/sample-stats.c $(STATS)/sample-stats.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $(STATS)/sample-stats.c -o $@

collect-samples.o: $(STATS)/collect-samples.c $(STATS)/collect-samples.h \
                   $(STATS)/sample-stats.h $(QUEUE)/D20-device-state.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $(STATS)/collect-samples.c -o $@

stats-equal.o: stats-equal.c stats-equal.h $(STATS)/sample-stats.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c stats-equal.c -o $@
