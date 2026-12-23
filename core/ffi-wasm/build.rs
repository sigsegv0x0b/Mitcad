use std::path::PathBuf;

fn main() {
    let manifest_dir = PathBuf::from(std::env::var("CARGO_MANIFEST_DIR").unwrap());
    // core/ffi-wasm -> repository root.
    let repo = manifest_dir
        .parent()
        .and_then(|core| core.parent())
        .expect("core/ffi-wasm must live inside the MitCad repository")
        .to_path_buf();
    let occt_build = std::env::var("MITCAD_OCCT_WASM_BUILD")
        .map(PathBuf::from)
        .unwrap_or_else(|_| repo.join("build/wasm/occt"));
    let occt = occt_build.join("include/opencascade");
    let emsdk = PathBuf::from(std::env::var("EMSDK").expect("EMSDK must point at the emsdk"));
    let ft = emsdk.join("upstream/emscripten/cache/sysroot/include/freetype2");

    let mut bridges: Vec<String> = vec![
        "src/lib.rs".into(),
        "src/brep_import.rs".into(),
        "src/memory.rs".into(),
        "src/mesh_shading.rs".into(),
        "src/update.rs".into(),
    ];
    let mut kernel_files: Vec<PathBuf> = std::fs::read_dir(manifest_dir.join("src/kernel"))
        .unwrap()
        .map(|e| e.unwrap().path())
        .filter(|p| p.extension().and_then(|e| e.to_str()) == Some("rs"))
        .collect();
    kernel_files.sort();
    for p in &kernel_files {
        let content = std::fs::read_to_string(p).unwrap();
        if content.contains("#[cxx::bridge") {
            bridges.push(format!(
                "src/kernel/{}",
                p.file_name().unwrap().to_string_lossy()
            ));
        }
    }
    println!("cargo:rerun-if-changed=src/kernel");
    println!("cargo:rerun-if-changed=src/lib.rs");
    println!("cargo:rerun-if-changed=src/brep_import.rs");
    println!("cargo:rerun-if-changed=src/memory.rs");
    println!("cargo:rerun-if-changed=src/mesh_shading.rs");
    println!("cargo:rerun-if-changed=src/update.rs");

    let mut build = cxx_build::bridges(&bridges);
    let mut cpp_files: Vec<PathBuf> = std::fs::read_dir(manifest_dir.join("cpp/bridge"))
        .unwrap()
        .map(|e| e.unwrap().path())
        .filter(|p| p.extension().and_then(|e| e.to_str()) == Some("cpp"))
        .collect();
    cpp_files.sort();
    for f in &cpp_files {
        build.file(f);
    }
    build
        .include(manifest_dir.join("cpp"))
        .include(repo.join("geometry/include"))
        .include(repo.join("geometry/io/include"))
        .include(repo.join("geometry/analysis/include"))
        .include(&occt)
        .include(&ft)
        .define("HAVE_FREETYPE", None)
        .define("MITCAD_VERSION", Some("\"0.95.0\""))
        .flag_if_supported("-std=c++17")
        .flag_if_supported("-fexceptions")
        .flag_if_supported("-fwasm-exceptions")
        .compile("mitcad_ffi_wasm_bridges");
    println!("cargo:rerun-if-changed=cpp/bridge");
}
