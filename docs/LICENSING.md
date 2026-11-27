# GPView licensing inventory

The root [LICENSE](../LICENSE) contains an MIT license with a 2021 Tian Shi copyright notice. The imported source also contains GPL version 3 or later notices. The repository does not yet declare a reconciled license for the combined source release.

## Existing notices

| Material | Existing notice or attribution | Release work |
| --- | --- | --- |
| Root license | MIT, Tian Shi, 2021 | Confirm scope after the source import |
| Most shared, desktop UI, and rendering files | Tian Shi and Ping Wang copyright, since 2015 | Preserve both authors and confirm intended release terms |
| Dynamics files listed below | GPL version 3 or later, Tian Shi, 2014–2015 | Preserve notices and reconcile with the root license |
| `src/dynamics/hmpath.cpp` and `mainQD.cpp` | No GPL grant in these files; the entry point credits Tian Shi and Ping Wang | Confirm intended terms alongside the neighboring dynamics files |
| `src/rendering/ContourPlot.h` | Refers to matplot by Dag Lindbo | Identify whether code was incorporated and retain any applicable terms |
| Application icon | Historical project asset | Confirm ownership and distribution terms |

The [GPL version 3 text](../LICENSES/GPL-3.0-or-later.txt) accompanies the imported GPL notices. The source headers allow version 3 or any later version. Adding the license text does not change existing grants or relicense other files.

The historical PDF manual and screenshots are excluded from the public tree. They contain obsolete contacts; the manual also carries an “All Right Reserved” notice. Confirm their terms before restoring them to a release.

## Files carrying explicit GPL notices

52 files carry the GNU GPL notice in their source headers:

- [`src/dynamics/1000.cpp`](../src/dynamics/1000.cpp)
- [`src/dynamics/1000.h`](../src/dynamics/1000.h)
- [`src/dynamics/1009.cpp`](../src/dynamics/1009.cpp)
- [`src/dynamics/1010.cpp`](../src/dynamics/1010.cpp)
- [`src/dynamics/1011.cpp`](../src/dynamics/1011.cpp)
- [`src/dynamics/1012.cpp`](../src/dynamics/1012.cpp)
- [`src/dynamics/1013.cpp`](../src/dynamics/1013.cpp)
- [`src/dynamics/1014.cpp`](../src/dynamics/1014.cpp)
- [`src/dynamics/1100.cpp`](../src/dynamics/1100.cpp)
- [`src/dynamics/1101.cpp`](../src/dynamics/1101.cpp)
- [`src/dynamics/1102.cpp`](../src/dynamics/1102.cpp)
- [`src/dynamics/1103.cpp`](../src/dynamics/1103.cpp)
- [`src/dynamics/1104.cpp`](../src/dynamics/1104.cpp)
- [`src/dynamics/1105.cpp`](../src/dynamics/1105.cpp)
- [`src/dynamics/1106.cpp`](../src/dynamics/1106.cpp)
- [`src/dynamics/1111.cpp`](../src/dynamics/1111.cpp)
- [`src/dynamics/1115.cpp`](../src/dynamics/1115.cpp)
- [`src/dynamics/1201.cpp`](../src/dynamics/1201.cpp)
- [`src/dynamics/1203.cpp`](../src/dynamics/1203.cpp)
- [`src/dynamics/1205.cpp`](../src/dynamics/1205.cpp)
- [`src/dynamics/1207.cpp`](../src/dynamics/1207.cpp)
- [`src/dynamics/1210.cpp`](../src/dynamics/1210.cpp)
- [`src/dynamics/1212.cpp`](../src/dynamics/1212.cpp)
- [`src/dynamics/1214.cpp`](../src/dynamics/1214.cpp)
- [`src/dynamics/1215.cpp`](../src/dynamics/1215.cpp)
- [`src/dynamics/1216.cpp`](../src/dynamics/1216.cpp)
- [`src/dynamics/1220.cpp`](../src/dynamics/1220.cpp)
- [`src/dynamics/CIoverlap20.cpp`](../src/dynamics/CIoverlap20.cpp)
- [`src/dynamics/CIoverlap20.h`](../src/dynamics/CIoverlap20.h)
- [`src/dynamics/anaCIcoe.cpp`](../src/dynamics/anaCIcoe.cpp)
- [`src/dynamics/anaCIcoe.h`](../src/dynamics/anaCIcoe.h)
- [`src/dynamics/anatrdn.cpp`](../src/dynamics/anatrdn.cpp)
- [`src/dynamics/anatrdn.h`](../src/dynamics/anatrdn.h)
- [`src/dynamics/cislater.cpp`](../src/dynamics/cislater.cpp)
- [`src/dynamics/cislater.h`](../src/dynamics/cislater.h)
- [`src/dynamics/collectfm.cpp`](../src/dynamics/collectfm.cpp)
- [`src/dynamics/collectfm.h`](../src/dynamics/collectfm.h)
- [`src/dynamics/createg09gjf.cpp`](../src/dynamics/createg09gjf.cpp)
- [`src/dynamics/createg09gjf.h`](../src/dynamics/createg09gjf.h)
- [`src/dynamics/gpvodeiv2.cpp`](../src/dynamics/gpvodeiv2.cpp)
- [`src/dynamics/gpvodeiv2.h`](../src/dynamics/gpvodeiv2.h)
- [`src/dynamics/gpvrang.cpp`](../src/dynamics/gpvrang.cpp)
- [`src/dynamics/gpvrang.h`](../src/dynamics/gpvrang.h)
- [`src/dynamics/hmpath.h`](../src/dynamics/hmpath.h)
- [`src/dynamics/moleculecom.cpp`](../src/dynamics/moleculecom.cpp)
- [`src/dynamics/moleculecom.h`](../src/dynamics/moleculecom.h)
- [`src/dynamics/readg09gjf.cpp`](../src/dynamics/readg09gjf.cpp)
- [`src/dynamics/readg09gjf.h`](../src/dynamics/readg09gjf.h)
- [`src/dynamics/set_para.cpp`](../src/dynamics/set_para.cpp)
- [`src/dynamics/set_para.h`](../src/dynamics/set_para.h)
- [`src/dynamics/slatoverlap19.cpp`](../src/dynamics/slatoverlap19.cpp)
- [`src/dynamics/slatoverlap19.h`](../src/dynamics/slatoverlap19.h)

## External libraries

VTK, FLTK, Armadillo, BLAS/LAPACK, and GSL are dependencies referenced by the source. Their code is not vendored in this checkout. Record exact dependency versions, applicable notices, and binary distribution requirements when the supported build is established.
