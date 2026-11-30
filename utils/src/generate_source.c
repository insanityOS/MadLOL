#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "MadLOL_frame_buffer.h"

#define PRINTABLE_CHAR_COUNT 95
#define BUFF_SIZE 256
#define BUFF_SIZE_MEGA 1028
#define PATH_LEN_MAX (BUFF_SIZE - 5)

// First and second param is UPPER_CASE font name (e.g. FREEMONO_10) as string, third param is same in choice of case
// (e.g. FreeMono_10) which is decorated into symbol name fontMap_FreeMono_10
static const char* header_format_s =
    "// File is automatically generated, see MadLOL project README for more details.\n#ifndef %s_H\n#define "
    "%s_H\n#include \"MadLOL_char.h\"\n\n\nMadLOL_TransFontMap fontMap_%s = {.char_bitmaps = {\n";

// First param is ID as int, second param is width as int, third param is height as int, fourth param is the
// string-formatted map (i.e. "XXX, XXX,\nXXX, XXX" for a 2 x 2 map). Forth param may be any literal format.
// This is a repeatable element.
static const char* element_format_s =
    "[%d] = (MadLOL_TransPattern){.size = (MadLOL_Size){.width = %d, .height = %d},\n.alphamap = (uint8_t[%d*%d]){\n%s}},\n";

// Terminal element, no parameters.
#define FOOTER_FORMAT_S "}};\n#endif"

// Simple format string for generating a single pixel's string for the element format string above.
static const char* pixel_format_s = "%d, ";

typedef struct {
  char id;
  uint64_t x_loc;
  uint16_t width;
  uint16_t height;
} char_bmp_data;

char_bmp_data get_char_data(char id, char* data_strings[PRINTABLE_CHAR_COUNT]) {
  char* substr;
  char_bmp_data data_block = {.id = id};

  if (!data_strings) {
    printf("get_char_data(): NULL pointer.\n");
    abort();
  }

  if (id >= 127 || id < 32) {
    printf("get_char_data(): Bad ID.\n");
    abort();
  }

  char* data_string = data_strings[id - 32];

  (void)strtok(data_string, "=");
  substr = strtok(NULL, " ");

  // Little weird to convert a string to an int and then to a char, but the metadata in the data string is a decimal
  // representation of an ASCII character.
  if ((char)atoi(substr) != id) {
    printf("get_char_data(): Data string contains incorrect ID: %s.\nShould be: %d.\n", substr, id);
    abort();
  }

  // Parse to x position
  (void)strtok(NULL, "=");
  substr = strtok(NULL, " ");

  data_block.x_loc = atoi(substr);

  // Skip y position as it is always zero.
  (void)strtok(NULL, "=");
  // Parse to width
  (void)strtok(NULL, "=");
  substr = strtok(NULL, " ");

  // Buffer both sides with empty pixels for rendering
  data_block.width = atoi(substr) + 2;

  // Parse to height
  (void)strtok(NULL, "=");
  substr = strtok(NULL, " ");

  data_block.height = atoi(substr);

  return data_block;
}

void cleanup_data_strings(char* data_strings[PRINTABLE_CHAR_COUNT]) {
  if (!data_strings) {
    printf("cleanup_data_strings(): NULL pointer.\n");
    abort();
  }

  for (uint16_t i = 0; i < BUFF_SIZE; i++) {
    if (!data_strings[i]) {
      free(data_strings[i]);
      data_strings[i] = NULL;
    }
  }

  return;
}

bool get_raw_data_strings(char* data_strings[PRINTABLE_CHAR_COUNT], const char* filename) {
  FILE* file = NULL;
  char str[BUFF_SIZE];

  if (!data_strings || !filename) {
    printf("get_raw_data_strings(): NULL pointer.\n");
    return false;
  }

  file = fopen(filename, "r");
  if (NULL == file) {
    printf("get_raw_data_strings(): File did not open correctly.\n");
    return false;
  }

  // Ignore first 4 lines of file
  (void)fgets(str, BUFF_SIZE, file);
  (void)fgets(str, BUFF_SIZE, file);
  (void)fgets(str, BUFF_SIZE, file);
  (void)fgets(str, BUFF_SIZE, file);

  for (uint16_t i = 0; i < PRINTABLE_CHAR_COUNT; i++) {
    data_strings[i] = (char*)malloc(sizeof(char) * BUFF_SIZE);

    if (!data_strings) {
      printf("get_raw_data_strings(): Out of memory?\n");
      fclose(file);
      return false;
    }

    if (!fgets(data_strings[i], BUFF_SIZE, file)) {
      printf("get_raw_data_strings(): Premature end of file.\n");
      fclose(file);
      return false;
    }
  }

  fclose(file);
  file = NULL;
  return true;
}

bool sanitize_args(int argc,
                   char* argv[],
                   char bmp_file[BUFF_SIZE],
                   char fnt_file[BUFF_SIZE],
                   char gen_file[BUFF_SIZE]) {
  struct stat buffer;
  uint16_t len_font_name;

  if (argc != 4) {
    printf(
        "Usage: generate_source [Font path] [Output directory] [Fontpack name]\n\t[Font path] is the path to the font "
        "file directory,\n\t[Output directory] is the path to the output directory\n\t[Fontpack name] is the name of "
        "the font pack and size separated by a dash\n\nE.g. generate_source ../fonts/ ../generated/ FreeMono-10 (when "
        "called from utils directory).\nIn this case, ../fonts/FreeMono-10.fnt, ../fonts/FreeMono-10.bmp, and "
        "../generated/ must all exist\n");
    return false;
  }

  if (PATH_LEN_MAX <= strnlen(argv[1], PATH_LEN_MAX)) {
    printf("Path and font name must be shorter than %d.\n", PATH_LEN_MAX);
    return false;
  }

  len_font_name = strnlen(argv[3], BUFF_SIZE) + 2;

  if (BUFF_SIZE - len_font_name <= strnlen(argv[2], BUFF_SIZE - len_font_name)) {
    printf(
        "Path to generated source directory must be shorter than %d as fontpack name is %d characters long (including "
        "filetype \".h\").\n",
        BUFF_SIZE - len_font_name, len_font_name);
    return false;
  }

  strncpy(bmp_file, argv[1], PATH_LEN_MAX);
  strcat(bmp_file, argv[3]);
  strcat(bmp_file, ".bmp");

  strncpy(fnt_file, argv[1], PATH_LEN_MAX);
  strcat(fnt_file, argv[3]);
  strcat(fnt_file, ".fnt");

  strncpy(gen_file, argv[2], PATH_LEN_MAX);
  strcat(gen_file, argv[3]);
  strcat(gen_file, ".h");

  if (stat(bmp_file, &buffer) != 0) {
    if (buffer.st_mode & S_IFDIR) {
      printf(".bmp file cannot be accessed.\n");
      return false;
    }
  }
  if (stat(fnt_file, &buffer) != 0) {
    if (buffer.st_mode & S_IFDIR) {
      printf(".fnt file cannot be accessed.\n");
      return false;
    }
  }
  if (stat(argv[2], &buffer) != 0) {
    if (!(buffer.st_mode & S_IFDIR)) {
      printf("Target directory does not exist.\n");
      return false;
    }
  }

  return true;
}

void cleanup_pixelmap_data(MadLOL_Alpha* alphamaps[128]) {
  if (!alphamaps) {
    printf("cleanup_pixelmap_data(): NULL pointer.\n");
    abort();
  }

  for (uint8_t i = 0; i < 128; i++) {
    if (alphamaps[i]) {
      free(alphamaps[i]);
      alphamaps[i] = NULL;
    }
  }

  return;
}

bool get_pixelmap_data(char_bmp_data bmp_metadata[128], MadLOL_Alpha* alphamaps[128], const char* filename) {
  FILE* bmp_file;
  bool retValue = true;

  if (!bmp_metadata || !alphamaps || !filename) {
    printf("get_pixelmap_data(): NULL pointer.\n");
    retValue = false;
    goto noclean;
  }

  // Allocate memory
  for (uint8_t i = 32; i < 127; i++) {
    uint32_t w, h;
    w = bmp_metadata[i].width;
    h = bmp_metadata[i].height;

    if (!(alphamaps[i] = (MadLOL_Alpha*)calloc(w * h, sizeof(MadLOL_Alpha)))) {
      printf("get_pixelmap_data(): Out of memory?\n");
      retValue = false;
      goto noclean;
    }
  }

  // Open file
  bmp_file = fopen(filename, "rb");
  if (!bmp_file) {
    printf("get_pixelmap_data(): File did not open correctly.\n");
    retValue = false;
    goto noclean;
  }
  // Seek to start
  fseek(bmp_file, 54, SEEK_SET);

  // Copy first character row
  for (uint16_t y = 0; y < bmp_metadata[32].height; y++) {
    for (uint8_t id = 32; id < 127; id++) {
      MadLOL_Alpha* map = alphamaps[id];
      uint16_t total_width = bmp_metadata[id].width;

      for (uint16_t x = 1; x < total_width - 1; x++) {
        int byte = fgetc(bmp_file);
        if (byte == EOF) {
          printf("get_pixelmap_data(): Unexpected EOF in BMP.\n");
          retValue = false;
          goto closefile;
        }

        map[((bmp_metadata[id].height - y - 1) * total_width) + x] = (MadLOL_Alpha)byte;

        // Skip 3 bytes, they are extra channel data identical to the first byte as the font map is exclusively white.
        if (-1 == fseek(bmp_file, 3, SEEK_CUR)) {
          printf("get_pixelmap_data(): Unexpected EOF in BMP.\n");
          retValue = false;
          goto closefile;
        }
      }
    }
  }

closefile:
  // Close file
  fclose(bmp_file);
  bmp_file = NULL;

noclean:

  return retValue;
}

bool generate_file(char_bmp_data bmp_metadata[128],
                   MadLOL_Alpha* alphamaps[128],
                   const char* filename,
                   const char* fontpack_name) {
  FILE* gen_file;
  bool retValue = true;
  char name_sanitized[BUFF_SIZE];
  char name_headerized[BUFF_SIZE];

  if (!bmp_metadata || !alphamaps || !filename || !fontpack_name) {
    printf("get_pixelmap_data(): NULL pointer.\n");
    retValue = false;
    goto noclean;
  }


  // Open file
  gen_file = fopen(filename, "w");
  if (!gen_file) {
    printf("generate_file(): Cannot open file for writing: %s.\n", filename);
    retValue = false;
    goto noclean;
  }

  // Generate header args
  strncpy(name_sanitized, fontpack_name, BUFF_SIZE - 1);
  name_sanitized[BUFF_SIZE - 1] = '\0';
  for (uint16_t i = 0; i < BUFF_SIZE; i++) {
    if ('\0' == name_sanitized[i])
      break;

    if ('-' == name_sanitized[i])
      name_sanitized[i] = '_';

    if (' ' == name_sanitized[i])
      name_sanitized[i] = '_';

    if ('.' == name_sanitized[i])
      name_sanitized[i] = '_';
  }

  strncpy(name_headerized, name_sanitized, BUFF_SIZE);

  for (uint16_t i = 0; i < BUFF_SIZE; i++) {
    if ('\0' == name_headerized[i])
      break;

    name_headerized[i] = toupper(name_headerized[i]);
  }

  // Push header
  if (0 > fprintf(gen_file, header_format_s, name_headerized, name_headerized, name_sanitized)) {
    printf("generate_file(): Error during file write.\n");
    retValue = false;
    goto closefile;
  }

  // Generate and push elements
  for (uint8_t id = 32; id < 127; id++) {
    char element[BUFF_SIZE_MEGA] = "";

    for (uint16_t y = 0; y < bmp_metadata[id].height; y++) {
      for (uint16_t x = 0; x < bmp_metadata[id].width; x++) {
        char substr[BUFF_SIZE] = "";
        snprintf(substr, BUFF_SIZE, pixel_format_s, (alphamaps[id])[bmp_metadata[id].width * y + x]);
        strcat(element, substr);
      }
      strcat(element, "\n");
    }

    if (0 > fprintf(gen_file, element_format_s, id, bmp_metadata[id].width, bmp_metadata[id].height, bmp_metadata[id].width, bmp_metadata[id].height, element)) {
      printf("generate_file(): Error during file write.\n");
      retValue = false;
      goto closefile;
    }
  }

  // Push footer
  if (0 > fprintf(gen_file, FOOTER_FORMAT_S)) {
    printf("generate_file(): Error during file write.\n");
    retValue = false;
    goto closefile;
  }

  // Close file

closefile:
  fclose(gen_file);
  gen_file = NULL;

noclean:
  return retValue;
}

int main(int argc, char* argv[]) {
  char bmp_file[BUFF_SIZE], fnt_file[BUFF_SIZE], gen_file[BUFF_SIZE];
  char* data_strings[PRINTABLE_CHAR_COUNT];
  char_bmp_data bmp_metadata[128] = {};
  MadLOL_Alpha* alphamaps[128];  // Non-printable character IDs remain NULL.

  if (!sanitize_args(argc, argv, bmp_file, fnt_file, gen_file)) {
    printf("Error sanitizing arguments.\n");
    return 1;
  }

  if (!get_raw_data_strings(data_strings, fnt_file)) {
    printf("Error populating the character data strings.\n");
    return 2;
  }

  for (uint8_t i = 32; i < 127; i++) {
    bmp_metadata[i] = get_char_data(i, data_strings);
  }

  cleanup_data_strings(data_strings);

  if (!get_pixelmap_data(bmp_metadata, alphamaps, bmp_file)) {
    printf("Error collecting pixel map data.\n");
    return 3;
  }

  if (!generate_file(bmp_metadata, alphamaps, gen_file, argv[3]))
  {
      printf("Error generating file.\n");
      return 4;
  }

  printf("File generation successful.\n");
  return 0;
}
