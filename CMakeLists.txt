idf_component_register(
  SRCS
    "src/Nvs.cpp"
  INCLUDE_DIRS
    "include"
  REQUIRES 
    nvs_flash
)