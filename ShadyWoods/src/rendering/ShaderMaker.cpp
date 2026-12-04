
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "rendering/ShaderMaker.h"
 

#pragma warning(disable:4996)
char* ShaderMaker::readShaderSource(const char* shaderFile)
{
	FILE* fp = fopen(shaderFile, "rb");

	if (fp == NULL) { return NULL; }

	fseek(fp, 0L, SEEK_END);
	long size = ftell(fp);

	fseek(fp, 0L, SEEK_SET);
	char* buf = new char[size + 1];
	fread(buf, 1, size, fp);

	buf[size] = '\0';
	fclose(fp);

	return buf;
}

GLuint ShaderMaker::createProgram(char* vertexfilename, char *fragmentfilename)
{
 
	int success;
	char infoLog[512];

 
	// Build the shader executables
	// Read the Vertex Shader code
	GLchar* VertexShader = readShaderSource(vertexfilename);
	// Print the VERTEX SHADER CODE to the console
	//cout << VertexShader;

	// Generate an identifier for the vertex shader
	GLuint vertexShaderId = glCreateShader(GL_VERTEX_SHADER);
	// Attach the vertex shader code to the identifier
	glShaderSource(vertexShaderId, 1, (const char**)&VertexShader, NULL);
	// Compile the Vertex Shader
	glCompileShader(vertexShaderId); 
	
	glGetShaderiv(vertexShaderId, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(vertexShaderId, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
	}



	// Read the Fragment Shader code
	const GLchar* FragmentShader = readShaderSource(fragmentfilename);
	// Print the FRAGMENT SHADER CODE to the console
	//cout << FragmentShader;

	// Generate an identifier for the FRAGMENT shader
	GLuint fragmentShaderId = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShaderId, 1, (const char**)&FragmentShader, NULL);
	// Compile the FRAGMENT Shader
	glCompileShader(fragmentShaderId);

	 
	glGetShaderiv(fragmentShaderId, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(fragmentShaderId, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

 
	// Create a program identifier and attach the two compiled shaders to it
	GLuint programId = glCreateProgram();

	glAttachShader(programId, vertexShaderId);
	glAttachShader(programId, fragmentShaderId);
	glLinkProgram(programId);
	
	return programId;
}
