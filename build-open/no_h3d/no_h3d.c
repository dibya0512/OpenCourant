/* OpenCourant built without the H3D result writer (Siemens' closed libh3dwriter / libh3dreader and their
 * headers): the entry points the engine's Fortran calls, written here from their names alone. The loader
 * reports the writer as absent, so a deck that asks for /H3D output stops with the engine's own message
 * 274; nothing else is ever called (H3D_DATA%IH3D guards every call), and each does nothing.
 * Results are read from the /ANIM and /TH files. AGPL-3.0-or-later, as the solver. */

void h3dlib_load_(int *ierror) { *ierror = 1; }

void c_h3d_add_string_() {}
void c_h3d_close_file_() {}
void c_h3d_create_1d_scalar_datatype_() {}
void c_h3d_create_1d_tensor_datatype_() {}
void c_h3d_create_1d_torsor_datatype_() {}
void c_h3d_create_1d_vector_datatype_() {}
void c_h3d_create_beams_() {}
void c_h3d_create_components_() {}
void c_h3d_create_displacement_datatype_() {}
void c_h3d_create_nodal_scalar_datatype_() {}
void c_h3d_create_nodal_tensor_datatype_() {}
void c_h3d_create_nodal_vector_datatype_() {}
void c_h3d_create_nodes_() {}
void c_h3d_create_oned_eroded_() {}
void c_h3d_create_quad_eroded_() {}
void c_h3d_create_quad_scalar_datatype_() {}
void c_h3d_create_quad_tensor_datatype_() {}
void c_h3d_create_quad_vector_datatype_() {}
void c_h3d_create_quads_() {}
void c_h3d_create_rbe2_() {}
void c_h3d_create_rbe3_() {}
void c_h3d_create_rbodies_() {}
void c_h3d_create_results_end_() {}
void c_h3d_create_rwalls_() {}
void c_h3d_create_sh3ns_() {}
void c_h3d_create_shell_eroded_() {}
void c_h3d_create_shell_scalar_datatype_() {}
void c_h3d_create_shell_tensor_datatype_() {}
void c_h3d_create_shell_vector_datatype_() {}
void c_h3d_create_shells_() {}
void c_h3d_create_skin_eroded_() {}
void c_h3d_create_skin_scalar_datatype_() {}
void c_h3d_create_skin_tensor_datatype_() {}
void c_h3d_create_skin_vector_datatype_() {}
void c_h3d_create_skins_() {}
void c_h3d_create_solid8n_() {}
void c_h3d_create_solid_eroded_() {}
void c_h3d_create_solid_scalar_datatype_() {}
void c_h3d_create_solid_tensor_datatype_() {}
void c_h3d_create_solid_vector_datatype_() {}
void c_h3d_create_sph_() {}
void c_h3d_create_sph_eroded_() {}
void c_h3d_create_sph_scalar_datatype_() {}
void c_h3d_create_sph_tensor_datatype_() {}
void c_h3d_create_springs_() {}
void c_h3d_create_truss_() {}
void c_h3d_eroded_oned_() {}
void c_h3d_eroded_quad_() {}
void c_h3d_eroded_shell_() {}
void c_h3d_eroded_skin_() {}
void c_h3d_eroded_solid_() {}
void c_h3d_eroded_sph_() {}
void c_h3d_export_library_version_() {}
void c_h3d_open_file_() {}
void c_h3d_reopen_file_() {}
void c_h3d_update_fvmbag_nodes_() {}
void c_h3d_update_nodal_fvmbag_scalar_() {}
void c_h3d_update_nodal_scalar_() {}
void c_h3d_update_nodal_tensor_() {}
void c_h3d_update_nodal_vector_() {}
void c_h3d_update_nodes_() {}
void c_h3d_update_oned_scalar_() {}
void c_h3d_update_oned_tensor_() {}
void c_h3d_update_oned_torsor_() {}
void c_h3d_update_oned_vector_() {}
void c_h3d_update_quad_scalar_() {}
void c_h3d_update_quad_tensor_() {}
void c_h3d_update_quad_vector_() {}
void c_h3d_update_shell_scalar_() {}
void c_h3d_update_shell_tensor_() {}
void c_h3d_update_shell_vector_() {}
void c_h3d_update_skin_scalar_() {}
void c_h3d_update_skin_tensor_() {}
void c_h3d_update_skin_vector_() {}
void c_h3d_update_solid_scalar_() {}
void c_h3d_update_solid_tensor_() {}
void c_h3d_update_solid_vector_() {}
void c_h3d_update_sph_scalar_() {}
void c_h3d_update_sph_tensor_() {}
void c_h3d_write_toc_() {}
