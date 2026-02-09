COMP=g++
FLAGS=-Wall
output: social_network.o network.o user.o post.o
	$(COMP) $(FLAGS) $^ -o $@
%.o: %.cpp
	$(COMP) $(FLAGS) -c $< -o $@
clean:
	rm *.o output
