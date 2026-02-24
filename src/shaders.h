#ifndef SHADERS_H
#define SHADERS_H

#include <glad/glad.h>

#include <stdio.h>
#include <stdlib.h>

static char *read_file_to_buffer(const char *filename) {

      // open file in read binary mode, which is safer as it
      // doesnt transform line engings (\r \n)
      FILE *f = fopen(filename, "rb");
      if (!f) {
            printf("ERROR: Could not open file %s\n", filename);
            return NULL;
      }

      // find out how big the file is
      // move "cursor" to end --> tell current position --> move cursor back
      fseek(f, 0, SEEK_END);
      long length = ftell(f);
      fseek(f, 0, SEEK_SET);

      // allocate length + 1 for null terminator
      char *buffer = (char *)malloc(length + 1);
      if (buffer) {
            fread(buffer, 1, length, f);
            buffer[length] = '\0';
      }

      fclose(f);
      return buffer;
}

static GLuint create_shader_program(const char *vert_path, const char *frag_path) {
      char *vert_src = read_file_to_buffer(vert_path);
      char *frag_src = read_file_to_buffer(frag_path);
      if (!vert_src || !frag_src)
            return 0;

      // compile the vertex shader
      GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
      glShaderSource(vertexShader, 1, (const GLchar **)&vert_src, NULL);
      glCompileShader(vertexShader);

      // ---------- ERROR CHECKING ----------
      int success;
      char infoLog[512];
      glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
      if (!success) {
            glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
            fprintf(stderr, "Vertex Compilation Error (%s):\n %s\n", vert_path, infoLog);
      }

      // compile fragment shader
      GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
      glShaderSource(fragmentShader, 1, (const GLchar **)&frag_src, NULL);
      glCompileShader(fragmentShader);

      // ---------- ERROR CHECKING -----------
      glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
      if (!success) {
            glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
            fprintf(stderr, "Fragment Compilation Error (%s):\n%s\n", frag_path, infoLog);
      }

      // link program
      GLuint program = glCreateProgram();
      glAttachShader(program, vertexShader);
      glAttachShader(program, fragmentShader);
      glLinkProgram(program);

      // ---------- ERROR CHECKING -----------
      glGetProgramiv(program, GL_LINK_STATUS, &success);
      if (!success) {
            glGetProgramInfoLog(program, 512, NULL, infoLog);
            fprintf(stderr, "Shader Linking Error:\n%s\n", infoLog);
      }

      // CLEANUP
      free(vert_src);
      free(frag_src);
      glDeleteShader(vertexShader);
      glDeleteShader(fragmentShader);

      return program;
}

#endif
