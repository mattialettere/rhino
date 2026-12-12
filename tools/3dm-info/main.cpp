// 3dm-info: legge un file .3dm e stampa un riepilogo per categoria.
#include "core/Document3dm.h"
#include <cstdio>
#include <map>
#include <string>

// Dettagli utili per i file reali: oggetti dentro le definizioni di blocco,
// nascosti/bloccati, facce dei B-rep con mesh di rendering salvata, validita'.
static void PrintDetails(const ONX_Model& m) {
  int inIdef = 0, hidden = 0, locked = 0, faces = 0, faceRenderMesh = 0, invalidBrep = 0;
  ONX_ModelComponentIterator it(m, ON_ModelComponent::Type::ModelGeometry);
  for (const ON_ModelComponent* c = it.FirstComponent(); c; c = it.NextComponent()) {
    const auto* mgc = ON_ModelGeometryComponent::Cast(c);
    if (!mgc) continue;
    if (const ON_3dmObjectAttributes* a = mgc->Attributes(nullptr)) {
      if (a->Mode() == ON::object_mode::idef_object) inIdef++;
      else if (a->Mode() == ON::object_mode::hidden_object || !a->IsVisible()) hidden++;
      else if (a->Mode() == ON::object_mode::locked_object) locked++;
    }
    if (const auto* b = ON_Brep::Cast(mgc->Geometry(nullptr))) {
      if (!b->IsValid()) invalidBrep++;
      for (int i = 0; i < b->m_F.Count(); i++) {
        faces++;
        if (b->m_F[i].Mesh(ON::render_mesh)) faceRenderMesh++;
      }
    }
  }
  std::printf("\nDettagli:\n");
  const ON_String units(ON_UnitSystem(m.m_settings.m_ModelUnitsAndTolerances.m_unit_system).ToString());
  std::printf("  %-50s %s\n", "Unita'", units.Array() ? units.Array() : "");
  std::printf("  %-50s %g\n", "Tolleranza assoluta", m.m_settings.m_ModelUnitsAndTolerances.m_absolute_tolerance);
  std::printf("  %-50s %d\n", "Oggetti dentro definizioni di blocco", inIdef);
  std::printf("  %-50s %d\n", "Oggetti nascosti", hidden);
  std::printf("  %-50s %d\n", "Oggetti bloccati", locked);
  std::printf("  %-50s %d\n", "Facce dei B-rep", faces);
  std::printf("  %-50s %d\n", "Facce con mesh di rendering salvata", faceRenderMesh);
  std::printf("  %-50s %d\n", "B-rep non validi (ON_Brep::IsValid)", invalidBrep);
  std::printf("  %-50s %d\n", "Viste delle finestre", m.m_settings.m_views.Count());
}

int main(int argc, char** argv) {
  if (argc < 2) { std::fprintf(stderr, "Uso: 3dm-info file.3dm [--log]\n"); return 2; }
  cad::InitLibrary();
  int rc = 0;
  {
    cad::Document3dm doc;
    std::string log;
    if (!doc.Load(argv[1], &log)) {
      std::fprintf(stderr, "ERRORE: impossibile leggere %s\n%s\n", argv[1], log.c_str());
      rc = 1;
    } else {
      const cad::ModelSummary s = doc.Summarize();
      std::printf("File: %s\nVersione file: Rhino %d (archivio %d)\nCreato da: %s\nUltima modifica: %s\n\n",
                  argv[1], s.rhinoVersion, s.archiveVersion, s.createdBy.c_str(), s.lastEditedBy.c_str());
      for (auto& [c, n] : s.counts)
        if (n) std::printf("  %-50s %d\n", cad::CategoryName(c), n);
      std::printf("\nClassi openNURBS:\n");
      for (auto& [c, n] : s.geometryClasses) std::printf("  %-50s %d\n", c.c_str(), n);
      PrintDetails(doc.Model());
      if (argc > 2 && !log.empty()) std::printf("\nLog di lettura:\n%s\n", log.c_str());
    }
  }
  cad::ShutdownLibrary();
  return rc;
}
