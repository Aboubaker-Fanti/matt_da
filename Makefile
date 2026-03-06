NAME		= Matt_daemon
CLIENT		= Ben_AFK

CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++11

INCDIR		= includes

SRCS		= srcs/main.cpp \
			  srcs/Client.cpp \
			  srcs/Tintin_reporter.cpp \
			  srcs/Matt_daemon.cpp srcs/bonus.cpp

CLIENT_SRCS	= srcs/Ben_AFK.cpp

all: $(NAME) $(CLIENT)

$(NAME): $(SRCS)
	$(CXX) $(CXXFLAGS) -I$(INCDIR) $(SRCS) -o $(NAME)

$(CLIENT): $(CLIENT_SRCS)
	$(CXX) $(CXXFLAGS) $(CLIENT_SRCS) -o $(CLIENT)

clean:
	@echo "Nothing to clean"

fclean:
	rm -f $(NAME) $(CLIENT)

re: fclean all

.PHONY: all clean fclean re
