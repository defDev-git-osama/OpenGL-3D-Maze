#include "ShaderClass.h"


// Function to get the contents of a file as a string
std::string GetFileContents(const char* filename)
{
	std::ifstream in(filename, std::ios::binary);
	if (!in.is_open()) {
		std::cerr << "Failed to open file: " << filename << "\n";
		throw std::runtime_error("File not found");
	}

	in.seekg(0, std::ios::end);
	std::streamsize size = in.tellg();
	if (size <= 0) {
		throw std::runtime_error("File is empty or unreadable");
	}

	std::string contents(size, '\0');
	in.seekg(0, std::ios::beg);

	in.read(&contents[0], size);
	return contents;
}
// Constructor that takes the file names of the vertex and fragment shaders
Shader::Shader(const char* vertexFile, const char* fragmentFile)
{
	std::string vertexCode = GetFileContents(vertexFile);
	std::string fragmentCode = GetFileContents(fragmentFile);

	const char* vertexSource = vertexCode.c_str();
	const char* fragmentSource= fragmentCode.c_str();

	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER); // Create a vertex shader
	glShaderSource(vertexShader, 1, &vertexSource, NULL); // Set the source code
	glCompileShader(vertexShader); // Compile the shader
	compileErrors(vertexShader, "VERTEX"); // Check for compilation errors


	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER); // Create a fragment shader
	glShaderSource(fragmentShader, 1, &fragmentSource, NULL); // Set the source code
	glCompileShader(fragmentShader); // Compile the shader
	compileErrors(fragmentShader, "FRAGMENT"); // Check for compilation errors

	ID = glCreateProgram(); // Create a shader program

	glAttachShader(ID, vertexShader); // Attach the vertex shader
	glAttachShader(ID, fragmentShader); // Attach the fragment shader
	glLinkProgram(ID); // Link the shader program
	compileErrors(ID, "PROGRAM"); // Check for compilation errors


	glDeleteShader(vertexShader); // Delete the vertex shader
	glDeleteShader(fragmentShader); // Delete the fragment shader 



}

void Shader::Activate()
{
	glUseProgram(ID);
}

void Shader::Delete()
{
	glDeleteProgram(ID);
}

void Shader::compileErrors(unsigned int shader, const char* type)
{
	GLint success;
	GLchar infoLog[1024];
	if (type != "PROGRAM")
	{
		glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
		if (!success)
		{
			glGetShaderInfoLog(shader, 1024, NULL, infoLog);
			std::cout << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
		}
	}
	else
	{
		glGetProgramiv(shader, GL_LINK_STATUS, &success);
		if (!success)
		{
			glGetProgramInfoLog(shader, 1024, NULL, infoLog);
			std::cout << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
		}
	}
}