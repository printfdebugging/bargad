int textured_square(int argc, char *argv[]);
int rotating_cube(int argc, char *argv[]);

enum prog
{
	prog_textured_square,
	prog_rotating_cube,
};

enum prog p = prog_rotating_cube;

int
main(int argc, char *argv[])
{
	switch(p)
	{
		case prog_textured_square: return textured_square(argc, argv);
		case prog_rotating_cube:   return rotating_cube(argc, argv);
	}
}
