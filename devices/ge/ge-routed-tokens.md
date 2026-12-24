# Routed host tokens

Tokens whose token-map word has bit 0 set never reach an ARM handler: the host interface forwards them to the geometry distributor or to the engines. [the GE page](README.md) and [software/ucode/ged.md](../../software/ucode/ged.md) give the layout of the map word; this page decodes it per token and says what each one does for the pipe. Every row cites its map word. The map word fields are **established** (decoded from `software/ucode/icu_map.tsv`, which is read from the ARM image); the effect column is **inferred** from those fields, the distributor and engine listings, and the library routine that sends the token.

In the geometry form (map bit 31 set) the fields are: the word offset of the attribute in the vertex record, the vertex flag, the float, unsigned and normalise flags, how many trailing components the hardware fills with defaults, how many bytes of the last data word are valid, and the component size. "Count" is the map word's count field as read, not a payload length.

## Colour, texture coordinate and vertex data

Each token carries one attribute of the current vertex. Vertex data are not converted by the ARM; the distributor stores the converted components at the record word shown.

| Token | Map word | Command | Count | Size | Record word | Defaults filled | Last-word bytes | Data | Sender | Effect | Grade |
|---|---|---|---|---|---|---|---|---|---|---|---|
| `HP_COLOR3B` | entry 0x930850c7 | 16 | 3 | byte | 8 | 1 | 3 | normalised | `__glkonim_Color3b` | Three signed bytes scaled into the colour range: the library packs red and green into the token word and sends blue in the following word, and the hardware fills alpha. | inferred |
| `HP_COLOR3D` | entry 0xfa485187 | 144 | 6 | double | 8 | 1 | 4 | float | `__glkonim_Color3d` | Current colour from three doubles narrowed to single precision; the hardware fills in alpha. | inferred |
| `HP_COLOR3F` | entry 0xda4850c7 | 144 | 3 | 32-bit | 8 | 1 | 4 | float | `__glkonim_Color3f` | Current colour from three floats taken as they are; the hardware fills in alpha. | inferred |
| `HP_COLOR3I` | entry 0xdb0850c7 | 16 | 3 | 32-bit | 8 | 1 | 4 | normalised | `__glkonim_Color3i` | Three signed integers, each in its own full word after the token, are scaled into the colour range; the hardware fills alpha, and the store routine writes three words. | inferred |
| `HP_COLOR3S` | entry 0xab0850c7 | 16 | 3 | short | 8 | 1 | 2 | normalised | `__glkonim_Color3s` | Three signed shorts scaled into the colour range, the first component in the token word's upper bits and the other two in the word after it; alpha is filled by the hardware. | inferred |
| `HP_COLOR3UB` | entry 0x938850c7 | 272 | 3 | byte | 8 | 1 | 3 | unsigned normalised | `__glkonim_Color3ub` | Three unsigned bytes normalised over the full byte range: two of them ride in the token word and the third opens the next word, while the hardware fills alpha. | inferred |
| `HP_COLOR3UI` | entry 0xdb8850c7 | 272 | 3 | 32-bit | 8 | 1 | 4 | unsigned normalised | `__glkonim_Color3ui` | Three unsigned integer words follow the token, one per component, each normalised over the unsigned integer range, and the hardware fills alpha for the colour. | inferred |
| `HP_COLOR3US` | entry 0xab8850c7 | 272 | 3 | short | 8 | 1 | 2 | unsigned normalised | `__glkonim_Color3us` | Three unsigned shorts, the first packed into the upper bits of the token word and the other two in the following word, are normalised and the hardware fills alpha. | inferred |
| `HP_COLOR4B` | entry 0x99085107 | 16 | 4 | byte | 8 | 0 | 4 | normalised | `__glkonim_Color4b` | Four signed bytes with alpha scaled into the colour range: two components sit in the token word and the other two in the word that follows. | inferred |
| `HP_COLOR4D` | entry 0xf8485007 | 144 | 0 | double | 8 | 0 | 4 | float | `__glkonim_Color4d` | Current colour from four doubles narrowed to single precision; alpha comes from the data. | inferred |
| `HP_COLOR4F` | entry 0xd8485107 | 144 | 4 | 32-bit | 8 | 0 | 4 | float | `__glkonim_Color4f` | Current colour from four floats taken as they are; alpha comes from the data. | inferred |
| `HP_COLOR4I` | entry 0xd9085107 | 16 | 4 | 32-bit | 8 | 0 | 4 | normalised | `__glkonim_Color4i` | Four signed integers, each occupying one word after the token, are scaled into the colour range to give red, green, blue and alpha; the store routine writes four words. | inferred |
| `HP_COLOR4S` | entry 0xb9085107 | 16 | 4 | short | 8 | 0 | 4 | normalised | `__glkonim_Color4s` | Four signed shorts with alpha: the first short shares the token word's upper bits and the remaining three sit in the words that follow, all scaled into the colour range. | inferred |
| `HP_COLOR4UB` | entry 0x99885107 | 272 | 4 | byte | 8 | 0 | 4 | unsigned normalised | `__glkonim_Color4ub` | Four unsigned bytes with alpha, two packed into the token word and two in the next word, normalised over the full unsigned byte range. | inferred |
| `HP_COLOR4UI` | entry 0xd9885107 | 272 | 4 | 32-bit | 8 | 0 | 4 | unsigned normalised | `__glkonim_Color4ui` | Four unsigned integer words after the token set red, green, blue and alpha of the current colour; each is normalised over the unsigned integer range. | inferred |
| `HP_COLOR4US` | entry 0xb9885107 | 272 | 4 | short | 8 | 0 | 4 | unsigned normalised | `__glkonim_Color4us` | Four unsigned shorts with alpha: the first sits in the upper bits of the token word and the other three follow in the words after it, each normalised. | inferred |

| Token | Map word | Command | Count | Size | Record word | Defaults filled | Last-word bytes | Data | Sender | Effect | Grade |
|---|---|---|---|---|---|---|---|---|---|---|---|
| `HP_TEXCOORD1D` | entry 0xfe496087 | 146 | 2 | double | 16 | 3 | 4 | float | `__glkonim_TexCoord1d` | Current texture coordinate of one double narrowed to single precision; the three remaining components get defaults. | inferred |
| `HP_TEXCOORD1F` | entry 0xde496047 | 146 | 1 | 32-bit | 16 | 3 | 4 | float | `__glkonim_TexCoord1f` | Current texture coordinate of one float taken as it is; the three remaining components get defaults. | inferred |
| `HP_TEXCOORD1I` | entry 0xde096047 | 18 | 1 | 32-bit | 16 | 3 | 4 | plain integer | `__glkonim_TexCoord1i` | Current texture coordinate of one signed integer converted without scaling; the three remaining components get defaults. | inferred |
| `HP_TEXCOORD1S` | entry 0xae096047 | 18 | 1 | short | 16 | 3 | 2 | plain integer | `__glkonim_TexCoord1s` | Current texture coordinate of one signed short converted without scaling; the three remaining components get defaults. | inferred |
| `HP_TEXCOORD2D` | entry 0xfc496107 | 146 | 4 | double | 16 | 2 | 4 | float | `__glkonim_TexCoord2d` | Current texture coordinate of two doubles narrowed to single precision; the last two components get defaults. | inferred |
| `HP_TEXCOORD2F` | entry 0xdc496087 | 146 | 2 | 32-bit | 16 | 2 | 4 | float | `__glkonim_TexCoord2f` | Current texture coordinate of two floats taken as they are; the last two components get defaults. | inferred |
| `HP_TEXCOORD2I` | entry 0xdc096087 | 18 | 2 | 32-bit | 16 | 2 | 4 | plain integer | `__glkonim_TexCoord2i` | Current texture coordinate of two signed integers converted without scaling; the last two components get defaults. | inferred |
| `HP_TEXCOORD2S` | entry 0xbc096087 | 18 | 2 | short | 16 | 2 | 4 | plain integer | `__glkonim_TexCoord2s` | Current texture coordinate of two signed shorts converted without scaling; the last two components get defaults. | inferred |
| `HP_TEXCOORD3D` | entry 0xfa496187 | 146 | 6 | double | 16 | 1 | 4 | float | `__glkonim_TexCoord3d` | Current texture coordinate of three doubles narrowed to single precision; the fourth component gets its default. | inferred |
| `HP_TEXCOORD3F` | entry 0xda4960c7 | 146 | 3 | 32-bit | 16 | 1 | 4 | float | `__glkonim_TexCoord3f` | Current texture coordinate of three floats taken as they are; the fourth component gets its default. | inferred |
| `HP_TEXCOORD3I` | entry 0xda0960c7 | 18 | 3 | 32-bit | 16 | 1 | 4 | plain integer | `__glkonim_TexCoord3i` | Current texture coordinate of three signed integers converted without scaling; the fourth component gets its default. | inferred |
| `HP_TEXCOORD3S` | entry 0xaa0960c7 | 18 | 3 | short | 16 | 1 | 2 | plain integer | `__glkonim_TexCoord3s` | Current texture coordinate of three signed shorts converted without scaling; the fourth component gets its default. | inferred |
| `HP_TEXCOORD4D` | entry 0xf8496007 | 146 | 0 | double | 16 | 0 | 4 | float | `__glkonim_TexCoord4d` | Current texture coordinate of four doubles narrowed to single precision; no component is defaulted. | inferred |
| `HP_TEXCOORD4F` | entry 0xd8496107 | 146 | 4 | 32-bit | 16 | 0 | 4 | float | `__glkonim_TexCoord4f` | Current texture coordinate of four floats taken as they are; no component is defaulted. | inferred |
| `HP_TEXCOORD4I` | entry 0xd8096107 | 18 | 4 | 32-bit | 16 | 0 | 4 | plain integer | `__glkonim_TexCoord4i` | Four signed integers after the token give the current texture coordinate s, t, r and q, converted without scaling and with no component defaulted. | inferred |
| `HP_TEXCOORD4S` | entry 0xb8096107 | 18 | 4 | short | 16 | 0 | 4 | plain integer | `__glkonim_TexCoord4s` | Four signed shorts give the current texture coordinate s, t, r and q; the first short shares the token word's upper 16 bits and the rest follow in the next words. | inferred |

| Token | Map word | Command | Count | Size | Record word | Defaults filled | Last-word bytes | Data | Sender | Effect | Grade |
|---|---|---|---|---|---|---|---|---|---|---|---|
| `HP_VERTEX2D` | entry 0xfc674107 | 206 | 4 | double | 0 | 2 | 4 | float | `__glkonim_Vertex2d` | Two doubles give x and y; the vertex completes, enters the open primitive, and z and w are filled with defaults. | inferred |
| `HP_VERTEX2F` | entry 0xdc674087 | 206 | 2 | 32-bit | 0 | 2 | 4 | float | `__glkonim_Vertex2f` | Two single floats for x and y complete the vertex and push it into the open primitive, with z and w filled by defaults. | inferred |
| `HP_VERTEX2I` | entry 0xdc274087 | 78 | 2 | 32-bit | 0 | 2 | 4 | plain integer | `__glkonim_Vertex2i` | Two integers for x and y, converted without scaling, complete a vertex that enters the open primitive; z and w take default values. | inferred |
| `HP_VERTEX2S` | entry 0xbc274087 | 78 | 2 | short | 0 | 2 | 4 | plain integer | `__glkonim_Vertex2s` | Signed short x and y form a vertex that enters the open primitive, and the defaults fill z and w. | inferred |
| `HP_VERTEX3D` | entry 0xfa674187 | 206 | 6 | double | 0 | 1 | 4 | float | `__glkonim_Vertex3d` | Three doubles give x, y and z; the vertex enters the open primitive with w filled by its default. | inferred |
| `HP_VERTEX3F` | entry 0xda6740c7 | 206 | 3 | 32-bit | 0 | 1 | 4 | float | `__glkonim_Vertex3f` | Three single floats give x, y and z of a vertex that enters the open primitive, and w takes its default. | inferred |
| `HP_VERTEX3I` | entry 0xda2740c7 | 78 | 3 | 32-bit | 0 | 1 | 4 | plain integer | `__glkonim_Vertex3i` | Three integers for x, y and z, converted without scaling, enter the open primitive as a vertex with w defaulted. | inferred |
| `HP_VERTEX3S` | entry 0xaa2740c7 | 78 | 3 | short | 0 | 1 | 2 | plain integer | `__glkonim_Vertex3s` | Three signed shorts for x, y and z make a vertex in the open primitive; the fourth component w is defaulted. | inferred |
| `HP_VERTEX4D` | entry 0xf8674007 | 206 | 0 | double | 0 | 0 | 4 | float | `__glkonim_Vertex4d` | Four doubles supply x, y, z and w; the vertex completes and enters the open primitive with no default applied. | inferred |
| `HP_VERTEX4F` | entry 0xd8674107 | 206 | 4 | 32-bit | 0 | 0 | 4 | float | `__glkonim_Vertex4f` | Four single floats supply all of x, y, z and w for a vertex that enters the open primitive without defaults. | inferred |
| `HP_VERTEX4I` | entry 0xd8274107 | 78 | 4 | 32-bit | 0 | 0 | 4 | plain integer | `__glkonim_Vertex4i` | Four integers supply x, y, z and w, converted without scaling, and the vertex enters the open primitive undefaulted. | inferred |
| `HP_VERTEX4S` | entry 0xb8274107 | 78 | 4 | short | 0 | 0 | 4 | plain integer | `__glkonim_Vertex4s` | Four signed shorts supply x, y, z and w for a vertex that enters the open primitive, and nothing is defaulted. | inferred |

## Index and normal tokens

| Token | Map word | Command | Count | Data | Record word | Sender | Effect | Grade |
|---|---|---|---|---|---|---|---|---|
| `HP_INDEXD` | entry 0xf848d887 | 145 | 2 | double | 12 | `__glkonim_Indexd` | Sets the current colour index from one double, two words after the token; the hardware converts it and stores it at vertex-record word 12. | inferred |
| `HP_INDEXF` | entry 0xd848d847 | 145 | 1 | single float | 12 | `__glkonim_Indexf` | Sets the current colour index from one single float held in the word after the token; the hardware converts it and stores it at vertex-record word 12. | inferred |
| `HP_INDEXI` | entry 0xd808d847 | 17 | 1 | integer | 12 | `__glkonim_Indexi` | An integer colour index occupies one word after the token and goes to vertex-record word 12 after conversion. | inferred |
| `HP_NORMAL3D` | entry 0xf847db87 | 143 | 6 | double | 13 | `__glkonim_Normal3d` | Three doubles x, y and z take six words after the token; the hardware converts them and stores the normal at vertex-record word 13. | inferred |
| `HP_NORMAL3F` | entry 0xd847dac7 | 143 | 3 | single float | 13 | `__glkonim_Normal3f` | Three single floats x, y and z occupy one word each after the token and are stored at vertex-record word 13 as the current normal. | inferred |

## Primitive begin tokens

A begin token runs a short stub in the distributor (one per primitive class). The stub loads the class register r48, the handler register r62 and the first vertex state into r49; the distributor tables are described in [software/ucode/ged.md](../../software/ucode/ged.md#how-an-entry-is-chosen). All ten tokens carry one zero payload word, because the primitive is chosen by the token number.

| Token | Map word | Command | Entry number | Stub address | Class register | Engine handler | Effect | Grade |
|---|---|---|---|---|---|---|---|---|
| `HP_BEGIN_POINTS` | entry 0xd8c20053 | 388 | 4 | at 0x10e | 1 | `mgesi_Points` | Opens a point list; each later vertex becomes one point. | inferred |
| `HP_BEGIN_LINES` | entry 0xd8c68053 | 397 | 13 | at 0x379 | 2 | `mgesi_LineStrip` | Opens independent segments; vertices pair up into lines. | inferred |
| `HP_BEGIN_LINELOOP` | entry 0xd8c30053 | 390 | 6 | at 0x130 | 6 | `mgesi_LineStrip` | Opens a closed polyline; the last vertex joins back to the first. | inferred |
| `HP_BEGIN_LINESTRIP` | entry 0xd8c28053 | 389 | 5 | at 0x1a2 | 5 | `mgesi_LineStrip` | Opens an open polyline; each vertex extends the previous segment. | inferred |
| `HP_BEGIN_TRIANGLES` | entry 0xd8c38053 | 391 | 7 | at 0x34b | 4 | `mgesi_Triangles` | Opens separate triangles taken three vertices at a time. | inferred |
| `HP_BEGIN_TSTRIP` | entry 0xd8c40053 | 392 | 8 | at 0x040 | 9 | `mgesi_TriangleStrip` | Opens a triangle strip where each vertex adds a triangle. | inferred |
| `HP_BEGIN_TFAN` | entry 0xd8c48053 | 393 | 9 | at 0x2a3 | 10 | `mgesi_TfanPolyEnd` | Opens a triangle fan; the stub also selects fan mode through a second handler. | inferred |
| `HP_BEGIN_QUADS` | entry 0xd8c50053 | 394 | 10 | at 0x1e5 | 7 | `mgesi_Quads` | Opens separate quadrilaterals taken four vertices at a time. | inferred |
| `HP_BEGIN_QSTRIP` | entry 0xd8c58053 | 395 | 11 | at 0x21a | 8 | `mgesi_QuadStrip` | Opens a quad strip where each vertex pair adds a quad. | inferred |
| `HP_BEGIN_POLYGON` | entry 0xd8c60053 | 396 | 12 | at 0x2b3 | 10 | `mgesi_TfanPolyEnd` | Opens a polygon; it runs the fan handlers with the fan-mode register cleared where the fan sets it. | inferred |

## Matrix tokens

Command numbers 131-204 select a slot of the engines' 64-entry handler table. `arm_matrixmode` rebinds slots 3-12 for the projection and texture matrices, so the handler shown is the one that runs while the matrix mode is modelview. Payload words follow the library routine that sends the token.

| Token | Map word | Command | Count | Handler slot | Modelview handler | Sender | Effect | Grade |
|---|---|---|---|---|---|---|---|---|
| `HP_FRUSTUM` | entry 0x7842d301 | 133 | 12 | 5 | `mgeb_Frustum_Modelview` | `__glkonim_Frustum` | Builds a perspective matrix from six doubles (left, right, bottom, top, near, far) and multiplies it into the current matrix. | inferred |
| `HP_LOADIDENTITY` | entry 0x5841d041 | 131 | 1 | 3 | `mgeb_LoadIdentity_Modelview` | `__glkonim_LoadIdentity` | Replaces the current matrix with the identity; the one payload word is a zero filler. | inferred |
| `HP_LOADMATRIXF` | entry 0x58625401 | 196 | 16 | 4 | `mgeb_LoadMatrix_Modelview` | `__glkonim_LoadMatrixf` | Overwrites the current matrix with sixteen floats in column-major order. | inferred |
| `HP_LOADMATRIXD` | entry 0x78625001 | 196 | 0 | 4 | `mgeb_LoadMatrix_Modelview` | `__glkonim_LoadMatrixd` | Overwrites the current matrix with sixteen doubles, a map count of zero meaning thirty-two words, converted on the way in. | inferred |
| `HP_MULTMATRIXF` | entry 0x58635401 | 198 | 16 | 6 | `mgeb_MultMatrix_Modelview` | `__glkonim_MultMatrixf` | Multiplies the current matrix by sixteen floats. | inferred |
| `HP_MULTMATRIXD` | entry 0x78635001 | 198 | 0 | 6 | `mgeb_MultMatrix_Modelview` | `__glkonim_MultMatrixd` | Multiplies the current matrix by sixteen doubles, again thirty-two words long. | inferred |
| `HP_ORTHO` | entry 0x7843d301 | 135 | 12 | 7 | `mgeb_Ortho_Modelview` | `__glkonim_Ortho` | Builds an orthographic matrix from six doubles and multiplies it into the current matrix. | inferred |
| `HP_POPMATRIX` | entry 0x58045041 | 8 | 1 | 8 | `mgeb_PopMatrix_Modelview` | `__glkonim_PopMatrix` | Pops the matrix stack, bringing back the saved matrix; the payload word is a zero filler. | inferred |
| `HP_PUSHMATRIX` | entry 0x5804d041 | 9 | 1 | 9 | `mgeb_PushMatrix_Modelview` | `__glkonim_PushMatrix` | Pushes a copy of the current matrix onto the stack; the payload word is a zero filler. | inferred |
| `HP_ROTATED` | entry 0x78655201 | 202 | 8 | 10 | `mgeb_Rotate_Modelview` | `__glkonim_Rotated` | Rotates by an angle about an axis, all four values doubles, by building a rotation and multiplying. | inferred |
| `HP_ROTATEF` | entry 0x58655101 | 202 | 4 | 10 | `mgeb_Rotate_Modelview` | `__glkonim_Rotatef` | Rotates by an angle about an axis, four floats, with the same engine rotation routine as the double form. | inferred |
| `HP_SCALED` | entry 0x7865d181 | 203 | 6 | 11 | `mgeb_Scale_Modelview` | `__glkonim_Scaled` | Scales the matrix rows by three double factors. | inferred |
| `HP_SCALEF` | entry 0x5865d0c1 | 203 | 3 | 11 | `mgeb_Scale_Modelview` | `__glkonim_Scalef` | Scales the matrix rows by three float factors. | inferred |
| `HP_TRANSLATED` | entry 0x78665181 | 204 | 6 | 12 | `mgeb_Translate_Modelview` | `__glkonim_Translated` | Adds a translation of three doubles into the current matrix. | inferred |
| `HP_TRANSLATEF` | entry 0x586650c1 | 204 | 3 | 12 | `mgeb_Translate_Modelview` | `__glkonim_Translatef` | Adds a translation of three floats into the current matrix. | inferred |

## Evaluator coordinate tokens

All six evaluator tokens share the one map word 0x51e0006f: register form, command 448, chain bit set, one payload word that goes to distributor register 0x28f. The coordinates follow in a chained entry. The library sends only the float forms.

| Token | Map word | Command | Count | Dimension word | Sender | Effect | Grade |
|---|---|---|---|---|---|---|---|
| `HP_EVAL_COORD1D` | entry 0x51e0006f | 448 | 1 | 1 | none | Double-precision one-dimensional coordinate; same map word as the float form, which the library sends instead. | inferred |
| `HP_EVAL_COORD1F` | entry 0x51e0006f | 448 | 1 | 1 | `__glKonEvalCoord1DGe11` | One-dimensional evaluator coordinate: the count word 1 starts the chained float that follows. | inferred |
| `HP_EVAL_COORD2D` | entry 0x51e0006f | 448 | 1 | 2 | none | Double-precision two-dimensional coordinate; shares the map word of the float form and has no sender. | inferred |
| `HP_EVAL_COORD2F` | entry 0x51e0006f | 448 | 1 | 2 | `__glKonEvalCoord2DGe11` | Two-dimensional evaluator coordinate: the count word 2 starts the two chained floats that follow. | inferred |
| `HP_EVAL_POINT1` | entry 0x51e0006f | 448 | 1 | 1 | none | Grid point of a one-dimensional map; the library calls the coordinate routine for it rather than sending this number. | inferred |
| `HP_EVAL_POINT2` | entry 0x51e0006f | 448 | 1 | 2 | none | Grid point of a two-dimensional map; not sent, the host walks the grid with the coordinate routine instead. | inferred |

## Packed vertex tokens

Each packed-vertex token is a whole vertex taken from an interleaved array. All share command 206, the vertex command of `HP_VERTEX4F`, and differ in the count field and in which attribute words follow x, y and z. The library sends a setup token first and a clean-up token last around each run of them.

| Token | Map word | Command | Count | Words after z | Sender | Effect | Grade |
|---|---|---|---|---|---|---|---|
| `HP_PVERTEX_V3F` | entry 0xd86740c7 | 206 | 3 | 0 | `__glkonSendPackedVertexV3F` | Position only: a vertex of three floats. | inferred |
| `HP_PVERTEX_V3F_C4UB` | entry 0xd8674107 | 206 | 4 | 1 | `__glkonSendPackedVertexV3F_C4UB` | Position and a colour packed into one word of four unsigned bytes. | inferred |
| `HP_PVERTEX_V3F_N3S` | entry 0xd8674107 | 206 | 4 | 1 | `__glkonSendPackedVertexV3F_N3S` | Position and a normal packed into one word: the first two signed shorts, with bit 0 replaced by the sign bit of the third (`__glkonSendPackedVertexV3F_N3S` lines 701-703); the engine rebuilds the third from unit length. | inferred |
| `HP_PVERTEX_V3F_C4UB_N3S` | entry 0xd8674147 | 206 | 5 | 2 | `__glkonSendPackedVertexV3F_C4UB_N3S` | Position, packed colour word and packed normal word. | inferred |
| `HP_PVERTEX_V3F_T2F` | entry 0xd8674147 | 206 | 5 | 2 | `__glkonSendPackedVertexV3F_T2F` | Position and a texture coordinate of two floats. | inferred |
| `HP_PVERTEX_V3F_C4UB_T2F` | entry 0xd8674187 | 206 | 6 | 3 | `__glkonSendPackedVertexV3F_C4UB_T2F` | Position, packed colour word and two texture floats. | inferred |
| `HP_PVERTEX_V3F_N3S_T2F` | entry 0xd8674187 | 206 | 6 | 3 | `__glkonSendPackedVertexV3F_N3S_T2F` | Position, packed normal word and two texture floats. | inferred |
| `HP_PVERTEX_V3F_C4UB_N3S_T2F` | entry 0xd86741c7 | 206 | 7 | 4 | `__glkonSendPackedVertexV3F_C4UB_N3S_T2F` | Position, packed colour, packed normal and two texture floats, the richest float form. | inferred |
| `HP_PVERTEX_V3F_T2S` | entry 0xd8674107 | 206 | 4 | 1 | `__glkonSendPackedVertexV3F_T2S` | Position and a texture coordinate of two signed shorts sharing one word. | inferred |
| `HP_PVERTEX_V3F_C4UB_T2S` | entry 0xd8674147 | 206 | 5 | 2 | `__glkonSendPackedVertexV3F_C4UB_T2S` | Position, packed colour word and a word of two short texture coordinates. | inferred |
| `HP_PVERTEX_V3F_N3S_T2S` | entry 0xd8674147 | 206 | 5 | 2 | `__glkonSendPackedVertexV3F_N3S_T2S` | Position, packed normal word and a word of two short texture coordinates. | inferred |
| `HP_PVERTEX_V3F_C4UB_N3S_T2S` | entry 0xd8674187 | 206 | 6 | 3 | `__glkonSendPackedVertexV3F_C4UB_N3S_T2S` | Position, packed colour, packed normal and short texture pair, the richest short form. | inferred |

## X server drawing tokens

The X server module stores the first payload word of each token at the FIFO pointer plus 32 times the token number and the rest at offset 0, so the offset column is 32 x token, where token is the token number (`HP_X_DATA6` is 0x147, giving 0x28e0), not the Command column, which is the number the map word carries to select a handler slot (128 for every `HP_X_DATA` token). Map words are in the pass form; the engine handler is the slot of the 64-entry handler table that the command number selects.

| Token | Map word | Command | Count | Handler slot | Engine handler | FIFO offset | Effect | Grade |
|---|---|---|---|---|---|---|---|---|
| `HP_X_LOADGC` | entry 0x5859db41 | 179 | 13 | 51 | `mgebi_XLoadGC` | 0x2520 | Loads thirteen words of graphics-context state: colours, write masks, raster op and framebuffer addresses. | inferred |
| `HP_X_LOADPOS` | entry 0x585a5901 | 180 | 4 | 52 | `mgebi_XLoadPosition` | 0x2540 | Sets the drawable origin and size, four words, that later drawing is relative to. | inferred |
| `HP_X_LOADSCISSOR` | entry 0x585b4901 | 182 | 4 | 54 | `mgesi_XLoadScissor` | 0x25a0 | Sets the scissor box for glyph drawing from four words. | inferred |
| `HP_X_DATA1` | entry 0x58400041 | 128 | 1 | 0 | none of its own ([below](#where-hp_x_data1-to-hp_x_data10-go)) | 0x2820 | Holds one word of the first items of a remainder list for the next X drawing command, which at one word can only be a point. The X module stores that word at FIFO pointer plus 0x2820. The next drawing command's handler consumes it ([below](#where-hp_x_data1-to-hp_x_data10-go)). | inferred |
| `HP_X_DATA2` | entry 0x58400081 | 128 | 2 | 0 | none of its own ([below](#where-hp_x_data1-to-hp_x_data10-go)) | 0x2840 | Holds two words of the first items of a remainder list for the next X drawing command: two points, or one rectangle or box corner. The X module stores the first word at FIFO pointer plus 0x2840. The next drawing command's handler consumes it ([below](#where-hp_x_data1-to-hp_x_data10-go)). | inferred |
| `HP_X_DATA3` | entry 0x584000c1 | 128 | 3 | 0 | none of its own ([below](#where-hp_x_data1-to-hp_x_data10-go)) | 0x2860 | Holds three words of the first items of a remainder list for the next X drawing command: three points, or one corner plus one point. The X module stores the first word at FIFO pointer plus 0x2860. The next drawing command's handler consumes it ([below](#where-hp_x_data1-to-hp_x_data10-go)). | inferred |
| `HP_X_DATA4` | entry 0x58400101 | 128 | 4 | 0 | none of its own ([below](#where-hp_x_data1-to-hp_x_data10-go)) | 0x2880 | Holds four words of the first items of a remainder list for the next X drawing command: four points, or two corners. The X module stores the first word at FIFO pointer plus 0x2880. The next drawing command's handler consumes it ([below](#where-hp_x_data1-to-hp_x_data10-go)). | inferred |
| `HP_X_DATA5` | entry 0x58400141 | 128 | 5 | 0 | none of its own ([below](#where-hp_x_data1-to-hp_x_data10-go)) | 0x28c0 | Holds five words of the first items of a remainder list for the next X drawing command: five points, or two corners and a point. The X module stores the first word at FIFO pointer plus 0x28c0. The next drawing command's handler consumes it ([below](#where-hp_x_data1-to-hp_x_data10-go)). | inferred |
| `HP_X_DATA6` | entry 0x58400181 | 128 | 6 | 0 | none of its own ([below](#where-hp_x_data1-to-hp_x_data10-go)) | 0x28e0 | Six-word preload, sent by the point and line routines and by the rectangle fills, so its words are either six points or three corners. The first word is stored at 32 x 0x147 = 0x28e0. The next drawing command's handler consumes all six ([below](#where-hp_x_data1-to-hp_x_data10-go)). | inferred |
| `HP_X_DATA7` | entry 0x584001c1 | 128 | 7 | 0 | none of its own ([below](#where-hp_x_data1-to-hp_x_data10-go)) | 0x2900 | Seven-word preload with no sender found. The GE.h note records no store at 0x2900 in kona.so, and a literal-offset search of its disassembly finds none. | inferred |
| `HP_X_DATA8` | entry 0x58400201 | 128 | 8 | 0 | none of its own ([below](#where-hp_x_data1-to-hp_x_data10-go)) | 0x2920 | Eight-word preload of four corner pairs, sent only by the rectangle fill routines: konDrawSolidRects, konSolidFillRects, konTiledCAccelFillRects, the konPolyFillRect family, konStippledCFillRects and konValidateClip. The first word is stored at 32 x 0x149 = 0x2920. | inferred |
| `HP_X_DATA9` | entry 0x58400241 | 128 | 9 | 0 | none of its own ([below](#where-hp_x_data1-to-hp_x_data10-go)) | 0x2940 | Nine-word preload with no sender found for its 0x2940 store in kona.so or the kernel objects. The table gives no shape: the nine words could be points or corner pairs. | inferred |
| `HP_X_DATA10` | entry 0x58400281 | 128 | 10 | 0 | none of its own ([below](#where-hp_x_data1-to-hp_x_data10-go)) | 0x2960 | Ten-word preload of five corner pairs, the largest preload and rectangle-only, so it is the rectangle fills' layout at a larger batch. The first word is stored at 32 x 0x14b = 0x2960. | inferred |
| `HP_X_POINT` | entry 0x58554841 | 170 | 1 | 42 | `mgesi_XPoint` | 0x2980 | Draws one absolute point in the foreground colour, clipped to the clip list. | inferred |
| `HP_X_POINT6` | entry 0x58554981 | 170 | 6 | 42 | `mgesi_XPoint` | 0x29a0 | Draws six absolute points in the foreground colour. | inferred |
| `HP_X_POINT24` | entry 0x58554e01 | 170 | 24 | 42 | `mgesi_XPoint` | 0x29c0 | Draws twenty-four absolute points in the foreground colour, the longest point burst. | inferred |
| `HP_X_POINT_R` | entry 0x5855c841 | 171 | 1 | 43 | `mgesi_XPointRel` | 0x29e0 | Draws one point given relative to the previous point. | inferred |
| `HP_X_POINT6_R` | entry 0x5855c981 | 171 | 6 | 43 | `mgesi_XPointRel` | 0x2a00 | Draws six points, each relative to the one before. | inferred |
| `HP_X_POINT24_R` | entry 0x5855ce01 | 171 | 24 | 43 | `mgesi_XPointRel` | 0x2a20 | Draws twenty-four points, each relative to the one before. | inferred |
| `HP_X_RECT` | entry 0x58564881 | 172 | 2 | 44 | `mgesi_XRect` | 0x2a40 | Fills one rectangle given as origin then width and height, clipped. | inferred |
| `HP_X_RECT6` | entry 0x58564b01 | 172 | 12 | 44 | `mgesi_XRect` | 0x2a60 | Fills six rectangles of origin, width and height, twelve words in all. | inferred |
| `HP_X_BOX` | entry 0x5856c881 | 173 | 2 | 45 | `mgesi_XBox` | 0x2a80 | Fills one box given by two corners, clipped to the clip list. | inferred |
| `HP_X_BOX6` | entry 0x5856cb01 | 173 | 12 | 45 | `mgesi_XBox` | 0x2aa0 | Fills six boxes of two corners each, twelve words in all. | inferred |
| `HP_X_SPANS` | entry 0x585748c1 | 174 | 3 | 46 | `mgesi_XSpans` | 0x2ac0 | Fills one span: a count of one, a start point and a width. | inferred |
| `HP_X_SPANS2` | entry 0x58574941 | 174 | 5 | 46 | `mgesi_XSpans` | 0x2ae0 | Fills two spans after a count word of two. | inferred |
| `HP_X_SPANS6` | entry 0x58574b41 | 174 | 13 | 46 | `mgesi_XSpans` | 0x2b00 | Fills six spans after a count word of six. | inferred |
| `HP_X_SEGMENT` | entry 0x5857c881 | 175 | 2 | 47 | `mgesi_XSegment` | 0x2b20 | Draws one line segment from two points. | inferred |
| `HP_X_LINE` | entry 0x58584881 | 176 | 2 | 48 | `mgesi_XLine` | 0x2b60 | Draws a connected polyline of two points; consecutive commands share an end point. | inferred |
| `HP_X_LINE6` | entry 0x58584b01 | 176 | 12 | 48 | `mgesi_XLine` | 0x2b80 | Draws a polyline of seven points, six connected segments. | inferred |
| `HP_X_LINE_R` | entry 0x5858c881 | 177 | 2 | 49 | `mgesi_XLineRel` | 0x2ba0 | Draws a two-point polyline with the points given relative to the previous one. | inferred |
| `HP_X_LINE6_R` | entry 0x5858cb01 | 177 | 12 | 49 | `mgesi_XLineRel` | 0x2bc0 | Draws six connected segments, every point relative to the previous one. | inferred |
| `HP_X_BGPOINT` | entry 0x58594841 | 178 | 1 | 50 | `mgesi_XBgPoint` | 0x2be0 | Draws one point in the background colour, the odd dash of a double-dashed line. | inferred |
| `HP_X_BGPOINT6` | entry 0x58594981 | 178 | 6 | 50 | `mgesi_XBgPoint` | 0x2c00 | Draws six points in the background colour. | inferred |
| `HP_X_BGPOINT24` | entry 0x58594e01 | 178 | 24 | 50 | `mgesi_XBgPoint` | 0x2c20 | Draws twenty-four points in the background colour. | inferred |

### Where HP_X_DATA1 to HP_X_DATA10 go

**Inferred** (from the map words in [icu_map.tsv](../../software/ucode/icu_map.tsv) set against the handler names in [ged_bound_table.tsv](../../software/ucode/ged_bound_table.tsv)). Three bits of a pass-form entry say how the words are delivered:

| Entry bit | Set means | Evidence |
|---|---|---|
| 14 | the handler at table index `command & 63` follows the words to the engine | clear on `X_DATA*`, `X_BDATA4`, `FOGI` and `FLUSH`; the integer fog parameter name goes alone as `FOGI` and `mgeb_Fogi` arrives with `FOGI_cont` |
| 12 | every engine receives the words | set on the bound `mgeb_` and `mgebi_` tokens, clear on the `mgesi_` and `mges_` ones but `DEFORMATION_MAP3_1D` |
| 11 | the distributor then moves to the next engine | set on the `mgesi_` tokens but `DEFORMATION_MAP3_1D` and on the `mgebi_` ones, clear on the `mgeb_` and `mges_` ones; `IncrGEDPtr` sends an entry with this bit alone (0x58400800) once per engine to skip |

`X_DATA1`-`X_DATA10` have all three clear. Their words go to the engine the distributor currently points at, with no handler, and wait there as the leading operands of the next command. The X drawing handler that follows reads all of them: it takes its operand count from register 0x19 (`mgesi_XPoint`, `ge.u` 0x529f), and the X module's remainder rule counts on that ([opengl.md](../../software/opengl/opengl.md)). The ARM uses the same command word without a count (0x58400000) to send words ahead of a handler address, the last payload word, which it writes to the engine port (`arm_evalstrip1d`, `arm1.u` 0x0c03dd6c). So `mgesi_BshRegisterWrite`, at table index 0, does not run for these tokens. The words are not register writes.

## Other routed tokens

Routed tokens that fit none of the families above. The map word of each is decoded in the same way; the handler slot is the engine handler table entry that the command number selects.

| Token | Map word | Command | Count | Handler slot | Handler bound | Effect | Grade |
|---|---|---|---|---|---|---|---|
| `HP_GET_LIGHT_ATTRIBS` | entry 0x58514841 | 162 | 1 | 34 | `mgesi_PushAttrLights` | Streams the lighting attribute blocks to the host reply port. The ARM injects it, with descriptor 0x58514800, inside the push-attributes read-back bracket, which supplies the count and completion word; the client's context-copy path also sends it bare, and the engine gives a bare send no completion word (inferred). | inferred |
| `HP_GEPASSCMD` | entry 0x58474041 | 142 | 1 | 14 | `mges_NullCommand` | Passes one command word to the engines. Inferred: entry bit 14 is set and bits 11 and 12 are clear, so handler-table index 14, the null-command routine, follows the word to one engine without moving the distributor on ([entry bits](#where-hp_x_data1-to-hp_x_data10-go)). Nothing sends it. | inferred |
| `HP_WRAM2CRAM` | entry 0x5846d441 | 141 | 17 | 13 | none | Takes seventeen words through the pass form into a slot that start-up binds to no engine routine, so the words are consumed without a handler running; nothing in the shipped software sends it. | inferred |
| `HP_BIND_2D_MIPMAP_TEXTURE` | entry 0x58505d81 | 160 | 22 | 32 | `mgebi_Bind2dMipmapTexture` | Loads a 2D mip-map texture description into the engine texture state: six words read from fixed offsets of the texture object, then sixteen words copied from the array that the object points to at offset 252; the sender first sends a linear-bind or bind token with five words. | inferred |
| `HP_SETCOLORNORMAL` | entry 0x52600067 | 192 | 1 | 0 | `mgesi_BshRegisterWrite` | Writes its one payload word as a mode value into distributor register 0x293; the library sends it only for the igloo-interface call with selector 0x81a1, after token 446. | inferred |

## Routed tokens decoded by their map word only

The other 75 routed tokens have no row above: 43 are listed in the table here and the 32 vertex-array loop tokens in the next sentences. Their map-word fields are **established** (decoded from `software/ucode/icu_map.tsv` and `software/ucode/hw_route.tsv`); the last column is the token's name in the generated [token table](../../formats/token/format.md) with that table's grade, and the effect is whatever that name says, **inferred**. The 32 vertex-array loop tokens `HP_VARRAY_LOOP00` to `HP_VARRAY_LOOP1F` (0x183-0x1a2) all share the geometry-form entry 0x80000051 with count 1 and command number 0; the vertex-array handler fills their hardware map slots ([Vertex arrays](README.md#vertex-arrays-hp_varray_set_cmds-hp_varray_bgn_loop-and-the-32-loop-tokens)). The handler-table slot of each token is in `hw_route.tsv`, but for the tokens [arm1.md](../../software/ucode/arm1.md) lists as not following the index rule (the geometry-form tokens, `FLUSH`, `SKIP*`, `DEFORM` and the `X_DATA` words) the slot does not name the handler that runs, so it is not repeated here. `HP_BEGIN_RECT` shares its map word 0xd8c50053 with `HP_BEGIN_QUADS` above.


| Token | Number | Map word | Form | Command | Count | Name in the token table |
|---|---|---|---|---|---|---|
| `HP_BEGIN_RECT` | 0x003 | entry 0xd8c50053 | geometry | 394 | 1 | `BEGIN_PRIMITIVE` (established) |
| `HP_MAPGRID1D` | 0x028 | entry 0x584cd101 | pass | 153 | 4 | `SET_UP_1D_EVALUATOR_GRID` (established) |
| `HP_MAPGRID2D` | 0x029 | entry 0x584d5201 | pass | 154 | 8 | `SET_UP_2D_EVALUATOR_GRID` (established) |
| `HP_MAPSPEC1D` | 0x02c | entry 0x584dd301 | pass | 155 | 12 | `SET_UP_1D_EVALUATOR_MAP_SPECIFICATION` (inferred) |
| `HP_MAPSPEC2D` | 0x02d | entry 0x584e5441 | pass | 156 | 17 | `SET_UP_2D_EVALUATOR_MAP_SPECIFICATION` (inferred) |
| `HP_END` | 0x071 | entry 0xd8c10055 | geometry | 386 | 1 | `END_OPEN_PRIMITIVE` (established) |
| `HP_INDEXS` | 0x075 | entry 0xa808d847 | geometry | 17 | 1 | `SET_CURRENT_COLOUR_INDEX_075` (inferred) |
| `HP_NORMAL3B` | 0x076 | entry 0x9107dac7 | geometry | 15 | 3 | `SET_CURRENT_NORMAL` (inferred) |
| `HP_NORMAL3I` | 0x079 | entry 0xd907dac7 | geometry | 15 | 3 | `SET_CURRENT_NORMAL_079` (inferred) |
| `HP_NORMAL3S` | 0x07a | entry 0xa907dac7 | geometry | 15 | 3 | `SET_CURRENT_NORMAL_07A` (inferred) |
| `HP_MATERIALF` | 0x097 | entry 0xd8408187 | geometry | 129 | 6 | `SET_MATERIAL_PARAMETER` (inferred) |
| `HP_MATERIALF_cont` | 0x098 | entry 0xd84f8507 | geometry | 159 | 4 | `CONTINUATION_ENTRY_FLOAT_MATERIAL_PARAMETER` (inferred) |
| `HP_MATERIALI` | 0x099 | entry 0xd84f808f | geometry | 159 | 2 | `SET_MATERIAL_PARAMETER_099` (inferred) |
| `HP_MATERIALI_cont` | 0x09a | entry 0xd8008507 | geometry | 1 | 4 | `CONTINUATION_ENTRY_INTEGER_MATERIAL_PARAMETER` (inferred) |
| `HP_EVAL_COORD1D_cont` | 0x09c | entry 0xf8474087 | geometry | 142 | 2 | `CONTINUATION_ENTRY_EVALUATOR_EVAL_COORD1D` (inferred) |
| `HP_EVAL_COORD1F_cont` | 0x09e | entry 0xd8474047 | geometry | 142 | 1 | `CONTINUATION_ENTRY_EVALUATOR_EVAL_COORD1F` (inferred) |
| `HP_EVAL_COORD2D_cont` | 0x0a0 | entry 0xf8474107 | geometry | 142 | 4 | `CONTINUATION_ENTRY_EVALUATOR_EVAL_COORD2D` (inferred) |
| `HP_EVAL_COORD2F_cont` | 0x0a2 | entry 0xd8474087 | geometry | 142 | 2 | `CONTINUATION_ENTRY_EVALUATOR_EVAL_COORD2F` (inferred) |
| `HP_EVAL_POINT1_cont` | 0x0a4 | entry 0xd8474047 | geometry | 142 | 1 | `CONTINUATION_ENTRY_EVALUATOR_EVAL_POINT1` (inferred) |
| `HP_EVAL_POINT2_cont` | 0x0a6 | entry 0xd8474087 | geometry | 142 | 2 | `CONTINUATION_ENTRY_EVALUATOR_EVAL_POINT2` (inferred) |
| `HP_FOGF` | 0x0b7 | entry 0x5840d141 | pass | 129 | 5 | `SET_FOG_PARAMETER` (established) |
| `HP_FOGI` | 0x0b8 | entry 0x58401049 | pass | 128 | 1 | `SET_FOG_PARAMETER_0B8` (unknown) |
| `HP_FOGI_cont` | 0x0b9 | entry 0x58015101 | pass | 2 | 4 | `CONTINUATION_ENTRY_INTEGER_FOG_PARAMETER` (established) |
| `HP_FLUSH` | 0x0c7 | entry 0x58410051 | pass | 130 | 1 | `FLUSH_VERTEX_PIPELINE` (inferred) |
| `HP_TBUS_1` | 0x0e2 | entry 0x5847c8c1 | pass | 143 | 3 | `WRITE_ONE_RASTER_BUS_WORD` (established) |
| `HP_LOAD_POST_TEX_SCALE_BIAS` | 0x0ed | entry 0x5850d901 | pass | 161 | 4 | `LOAD_POST_TEXTURE_SCALE_BIAS` (established) |
| `HP_X_LOADCLIP` | 0x12b | entry 0x585ad141 | pass | 181 | 5 | `WINDOW_SYSTEM_CLIP_LOAD` (established) |
| `HP_X_BDATA4` | 0x145 | entry 0x58401101 | pass | 128 | 4 | `WINDOW_SYSTEM_FOUR_WORD_DATA_PRELOAD` (inferred) |
| `HP_X_SEGMENT6` | 0x15a | entry 0x5857cb01 | pass | 175 | 12 | `DRAW_LINE_SEGMENTS_15A` (inferred) |
| `HP_DIAG_RESERVED0` | 0x16a | entry 0x00200061 | register | 64 | 1 | `RESERVED_DIAGNOSTIC_TOKEN_0` (inferred) |
| `HP_DIAG_RESERVED1` | 0x16b | entry 0x00200061 | register | 64 | 1 | `RESERVED_DIAGNOSTIC_TOKEN_1` (inferred) |
| `HP_GED_NOP` | 0x172 | entry 0x00300071 | register | 96 | 1 | `DISTRIBUTOR_NO_OP_PADDING_WORD` (inferred) |
| `HP_SWAPTMESH` | 0x1a9 | entry 0xd8c18057 | geometry | 387 | 1 | `SWAP_TRIANGLE_MESH_VERTEX` (inferred) |
| `HP_REFERENCE_PLANE` | 0x1bd | entry 0x78485a01 | pass | 144 | 8 | `SET_REFERENCE_PLANE` (established) |
| `HP_DEFORM` | 0x1bf | entry 0x52400067 | register | 128 | 1 | `DEFORMATION_CONTROL` (inferred) |
| `HP_DEFORMATION_MAP3_1F` | 0x1c0 | entry 0x586ed7c1 | pass | 221 | 31 | `DEFORMATION_MAP` (inferred) |
| `HP_DEFORMATION_MAP3_1D` | 0x1c1 | entry 0x586fd1c9 | pass | 223 | 7 | `DEFORMATION_MAP_1C1` (inferred) |
| `HP_DEFORMATION_MAP3_1D_cont` | 0x1c2 | entry 0x786ed601 | pass | 221 | 24 | `CONTINUATION_ENTRY_DOUBLE_DEFORMATION_MAP` (inferred) |
| `HP_LOAD_IDENTITY_DEFORMATION` | 0x1c3 | entry 0x386f5041 | pass | 222 | 1 | `LOAD_IDENTITY_DEFORMATION` (inferred) |
| `HP_BEGIN_SUBDIV_PATCH` | 0x1d4 | entry 0xd8ca8053 | geometry | 405 | 1 | `BEGIN_PRIMITIVE_1D4` (inferred) |
| `HP_SKIP2` | 0x1d8 | entry 0x00600077 | register | 192 | 1 | `SKIP_2_WORDS` (inferred) |
| `HP_SKIP4` | 0x1d9 | entry 0x006000f7 | register | 192 | 3 | `SKIP_4_WORDS` (inferred) |
| `HP_SKIP5` | 0x1da | entry 0x00600137 | register | 192 | 4 | `SKIP_5_WORDS` (inferred) |
