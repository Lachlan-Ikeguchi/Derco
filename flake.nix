{
  description = "Derco computer vision processing pipeline.";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs =
    {
      self,
      nixpkgs,
      flake-utils,
      ...
    }:
    flake-utils.lib.eachDefaultSystem (
      system:
      let
        pkgs = nixpkgs.legacyPackages.${system};
        llvm = pkgs.llvmPackages_23;
      in
      {
        devShells.default = pkgs.mkShell {
          packages = with pkgs; [
            clang
            llvm.clang-tools # clang-tidy, clang-format
            clang-analyzer # scan-build
            cmake
            ninja
            pkg-config
            gnumake
            cppcheck
            valgrind
            libcamera
            libcamera.dev
          ];
        };

        packages.default = pkgs.clangStdenv.mkDerivation {
          pname = "derco-server";
          version = "0.1.0";

          src = ./server;

          nativeBuildInputs = with pkgs; [
            gnumake
            cmake
            ninja
            pkg-config
            clang
            llvm.clang-tools # clang-tidy
            clang-analyzer # scan-build
            cppcheck
          ];

          buildInputs = with pkgs; [
            libcamera
            libcamera.dev
          ];

          CMAKE_GENERATOR = "Ninja";

          dontUseCmakeConfigure = true;
          dontUseCmakeBuild = true;

          # stdenv's fortify hardening injects -O2 -D_FORTIFY_SOURCE=2 into
          # every compile. glibc's fortify wrappers then trip clang's
          # -Wused-but-marked-unused under -Weverything -Werror, failing the
          # build on header constructs, not user code. Local (non-nix) builds
          # have no hardening flags at all, so disable fortify to match.
          hardeningDisable = [ "fortify" ];

          # Makefile chain: build -> check -> config (cmake, scan-build, clang-tidy, cppcheck), then cmake --build.
          #
          # clang-tidy bypasses the cc wrapper, so it never receives the
          # system include paths the wrapper injects from its nix-support
          # flag files (glibc, libstdc++). Exporting them through CXXFLAGS
          # makes cmake record them in compile_commands.json, which
          # clang-tidy reads. (The clang-tidy wrapper's own CPATH injection
          # does not reach compilation-database driver runs.)
          buildPhase = ''
            wrapper=${pkgs.clangStdenv.cc}
            export CXXFLAGS="$(cat "$wrapper/nix-support/libc-cflags") $(cat "$wrapper/nix-support/libcxx-cxxflags")"
            make build
          '';

          # CMakeLists.txt sets CMAKE_RUNTIME_OUTPUT_DIRECTORY to <src>/bin.
          installPhase = ''
            mkdir -p $out/bin
            cp bin/derco-server $out/bin/
          '';
        };
      }
    );
}
