{
  description = "Derco computer vision processing pipeline.";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = { self, nixpkgs, flake-utils }: {
      flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = nixpkgs.legacyPackages.${system};
        in {
            devShells.default = pkgs.mkShell {
                packages = [ pkgs.clang pkgs.gnumake pkgs.cmake pkgs.libcamera.dev ];
            };

            packages.default = pkgs.stdenv.mkDerivation {
                pname = "Derco server";
                version = "0.1";

                src = ./server;

                buildPhase = ''
                    make build
                '';

                installPhase = ''
                    echo "installing"
                '';
            };
        };
      );
  };
}
