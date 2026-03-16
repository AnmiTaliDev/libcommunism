project(
  'libcommunism',
  'c',
  version : '1.0.0',
  license : 'Unlicense',
  default_options : [
    'c_std=c11',
    'warning_level=3',
  ],
)

inc = include_directories('include')

lib = library(
  'communism',
  'src/communism.c',
  include_directories : inc,
  install : true,
)

install_headers('include/communism.h', subdir : 'communism')

pkg = import('pkgconfig')
pkg.generate(
  lib,
  name        : 'libcommunism',
  description : 'Satirical wealth-redistribution library — mocking communism and left-authoritarianism',
  url         : 'https://github.com/AnmiTaliDev/libcommunism',
)

# Tests
test_exe = executable(
  'test_communism',
  'test/test_communism.c',
  include_directories : inc,
  link_with : lib,
)

test('communism', test_exe)
