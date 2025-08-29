project(
  'gcompat',
  'c',
  version: '1.1.0',
  license: 'MIT',
  meson_version: '>= 1.0.0',
  default_options: [
    'c_std=c99',
    'warning_level=2',
    'buildtype=release',
    'prefix=/usr/local',
  ],
)

cc = meson.get_compiler('c')

arch_defaults = {
  'x86_64': ['/lib/ld-musl-x86_64.so.1', 'ld-linux-x86-64.so.2'],
  'i686': ['/lib/ld-musl-i386.so.1', 'ld-linux.so.2'],
  'aarch64': ['/lib/ld-musl-aarch64.so.1', 'ld-linux-aarch64.so.1'],
  'armv6l': ['/lib/ld-musl-armel.so.1', 'ld-linux.so.3'],
  'armv7l': ['/lib/ld-musl-armhf.so.1', 'ld-linux-armhf.so.3'],
  'ppc64': ['/lib/ld-musl-powerpc64.so.1', 'ld64.so.2'],
  'ppc64le': ['/lib/ld-musl-powerpc64le.so.1', 'ld64.so.2'],
  'ppc': ['/lib/ld-musl-powerpc.so.1', 'ld.so.1'],
  's390x': ['/lib/ld-musl-s390x.so.1', 'ld64.so.1'],
  'mips': ['/lib/ld-musl-mips.so.1', 'ld.so.1'],
  'mips64': ['/lib/ld-musl-mips64.so.1', 'ld.so.1'],
  'mips64r6': ['/lib/ld-musl-mips64.so.1', 'ld.so.1'],
  'mips64el': ['/lib/ld-musl-mips64el.so.1', 'ld.so.1'],
  'mips64r6el': ['/lib/ld-musl-mips64el.so.1', 'ld.so.1'],
  'mipsr6': ['/lib/ld-musl-mips.so.1', 'ld.so.1'],
  'mipsel': ['/lib/ld-musl-mipsel.so.1', 'ld.so.1'],
  'mipsr6el': ['/lib/ld-musl-mipsel.so.1', 'ld.so.1'],
  'riscv32': ['/lib/ld-musl-riscv32.so.1', 'ld-linux-riscv32-ilp32d.so.1'],
  'riscv64': ['/lib/ld-musl-riscv64.so.1', 'ld-linux-riscv64-lp64d.so.1'],
  'loongarch64': ['/lib/ld-musl-loongarch64.so.1', 'ld-linux-loongarch-lp64d.so.1'],
  'sparc64': ['/lib/ld-musl-sparc64.so.1', 'ld-linux.so.2'],
}

linker_path = get_option('linker_path')
if linker_path == ''
  if host_machine.cpu() in arch_defaults
    linker_path = arch_defaults[host_machine.cpu()][0]
  else
    error('Unknown architecture ' + host_machine.cpu() + '. Please specify linker_path.')
  endif
endif

loader_name = get_option('loader_name')
if loader_name == ''
  if host_machine.cpu() in arch_defaults
    loader_name = arch_defaults[host_machine.cpu()][1]
  else
    error('Unknown architecture ' + host_machine.cpu() + '. Please specify loader_name.')
  endif
endif

static_pie_ok = false
if cc.has_argument('-static-pie')
  static_pie_ok = true

  # Checking for "-static-pie" argument is not enough: some toolchains have a
  # "-static-pie" option but are still unable to create static PIEs executables
  # for the host. In such case, gcc fallbacks to creating dynamically linked
  # executables, which won't work in a program loader.
  # This tries to detect if the toolchain is capable of creating static PIEs.
  readelf = find_program('readelf', required: false)
  if readelf.found()
    static_pie_test_src = configure_file(
      output: 'static_pie_test_temp.c',
      command: [
        'sh',
        '-c', '''echo 'int main(){return 0;}' > @OUTPUT@''',
      ],
    )
    static_pie_test_exe_path = meson.current_build_dir() / 'static_pie_test_temp'
    cc_result = run_command(
      cc.cmd_array(),
      '-o', static_pie_test_exe_path,
      static_pie_test_src,
      '-static-pie',
      check: false,
    )

    if cc_result.returncode() != 0
      warning('Failed to compile static-pie program with toolchain.')
    else
      readelf_result = run_command(readelf, '-l', static_pie_test_exe_path, check: false)
      if readelf_result.returncode() != 0
        warning('Failed to parse static-pie program with readelf.')
      else
        if 'Requesting program interpreter' in readelf_result.stdout()
          message('Host does not support static PIEs. Falling back to static.')
          static_pie_ok = false
        endif
      endif
    endif
  endif
endif

static_flag = static_pie_ok ? '-static-pie' : '-static'

cflags = [
  '-D_BSD_SOURCE',
  '-fPIC',
  '-Wall',
  '-Wextra',
  '-Wno-frame-address',
  '-Wno-unused-parameter',
]
link_args = []

libucontext = dependency('', required: false)
if get_option('with_libucontext')
  libucontext = dependency('libucontext', required: true)
  cflags += '-DWITH_LIBUCONTEXT'
  link_args += ['-Wl,--no-as-needed', '-lucontext']
endif

obstack = dependency('', required: false)
if get_option('with_obstack')
  obstack = dependency(
    'obstack',
    'obstack-standalone',
    'musl-obstack',
    required: true,
  )
  cflags += '-DWITH_OBSTACK'
  link_args += ['-Wl,--no-as-needed', '-lobstack']
endif

libgcompat_sources = [
  'libgcompat/alias.h',
  'libgcompat/internal.h',
  'libgcompat/ctype.c',
  'libgcompat/cxx_thread.c',
  'libgcompat/dlfcn.c',
  'libgcompat/error.c',
  'libgcompat/execinfo.c',
  'libgcompat/fcntl.c',
  'libgcompat/fenv.c',
  'libgcompat/gnulib.c',
  'libgcompat/grp.c',
  'libgcompat/internal.c',
  'libgcompat/locale.c',
  'libgcompat/malloc.c',
  'libgcompat/math.c',
  'libgcompat/misc.c',
  'libgcompat/netdb.c',
  'libgcompat/pthread.c',
  'libgcompat/pwd.c',
  'libgcompat/random_r.c',
  'libgcompat/readlink.c',
  'libgcompat/realpath.c',
  'libgcompat/resolv.c',
  'libgcompat/resource.c',
  'libgcompat/setjmp.c',
  'libgcompat/signal.c',
  'libgcompat/socket.c',
  'libgcompat/stdio.c',
  'libgcompat/stdlib.c',
  'libgcompat/string.c',
  'libgcompat/sysctl.c',
  'libgcompat/syslog.c',
  'libgcompat/time.c',
  'libgcompat/ucontext.c',
  'libgcompat/uio.c',
  'libgcompat/unistd.c',
  'libgcompat/utmp.c',
  'libgcompat/version.c',
  'libgcompat/wchar.c',
]

libgcompat = shared_library(
  'gcompat',
  libgcompat_sources,
  link_args: link_args,
  dependencies: [libucontext, obstack],
  c_args: cflags + ['-include', 'config.h'],
  soversion: '0',
  install: true,
)

conf_data = configuration_data()
libgcompat_libname = libgcompat.full_path().split('/')[-1]
libgcompat_install_path = get_option('prefix') + '/' + get_option('libdir') + '/' + libgcompat_libname
conf_data = configuration_data()
conf_data.set_quoted('LIBGCOMPAT', libgcompat_install_path)
conf_data.set_quoted('LINKER', linker_path)
conf_data.set_quoted('LOADER', loader_name)
configure_file(output: 'config.h', configuration: conf_data)

executable(
  loader_name,
  'loader/loader.c',
  install_dir: get_option('loader_install_dir'),
  c_args: cflags + ['-include', 'config.h'],
  link_args: [static_flag],
  install: true,
)

if get_option('loader_install_dir') == '/lib' and host_machine.cpu_family() in [
  'x86_64',
  'aarch64',
  'ppc64',
  's390x',
  'mips64',
  'riscv64',
  'loongarch64',
  'sparc64',
]
  install_symlink(
    loader_name,
    pointing_to: '../lib/' + loader_name,
    install_dir: '/lib64',
  )
endif

if get_option('install_libc_symlinks')
  glibc_compat_libs = [
    'libc.so.6',
    'libcrypt.so.1',
    'libm.so.6',
    'libpthread.so.0',
    'libresolv.so.2',
    'librt.so.1',
    'libutil.so.1',
  ]
  foreach lib : glibc_compat_libs
    install_symlink(
      lib,
      pointing_to: libgcompat_libname,
      install_dir: get_option('libdir'),
    )
  endforeach
endif
