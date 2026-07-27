#ifdef _GL
namespace Pengine::Bindable {
    template<typename VertexType>
    Model<VertexType>::Model(std::vector<VertexType> vertices, std::vector<unsigned int> indices)
    : wt(WatchTower::GetInstance()), stride(sizeof(VertexType))
    {Build(vertices, indices);}

    template<typename VertexType>
    Model<VertexType>::Model()
    : wt(WatchTower::GetInstance()), stride(sizeof(VertexType))
    {}

    template<typename VertexType>
    Model<VertexType>::~Model(){
        if(vbo)GL::DeleteBuffers(1, &vbo);
        if(ebo)GL::DeleteBuffers(1, &ebo);
    }

    template<typename VertexType>
    void Model<VertexType>::Build(const json& data){
        std::vector<VertexType> vertices;
        for (auto& v : data.value("vertices", json::array({}))){
            VertexType vertex = VertexType();
            vertex.LoadJson(v);
            vertices.push_back(vertex);
        }
        if(vertices.size() == 0)wt.Warn("you are creating an object with no vertex");

        std::vector<unsigned int> indices = data.value("indices", json::array({}));

        Build(vertices, indices);
    }

    template<typename VertexType>
    void Model<VertexType>::Build(std::vector<VertexType> vertices, std::vector<unsigned int> indices){
        verticesCount = vertices.size();
        indicesCount = indices.size();
        hasIndices = !indices.empty();

        #ifdef _EDITOR
        data["vertices"] = json::array();
        for(auto& vertex : vertices){
            data["vertices"].push_back(vertex.ToJson());
        }
        data["indices"] = indices;
        #endif

        if(!GL::loaded){
            WT_Error("you are using a graphical thing when OpenGL is not loaded yet");
        }

        if(vao)GL::DeleteVertexArrays(1, &vao);
        if(vbo)GL::DeleteBuffers(1, &vbo);
        if(ebo)GL::DeleteBuffers(1, &ebo);
        
        GL::GenVertexArrays(1, &vao);
        GL::GenBuffers(1, &vbo);
        
        if (hasIndices) {
            GL::GenBuffers(1, &ebo);
        }
        
        Bind();

        for (auto& attribute : VertexType::GetAttributes()){
            GL::EnableVertexAttribArray(attribute.slot);
            GL::VertexAttribPointer(
                attribute.slot, 
                attribute.count, 
                attribute.type, 
                GL_FALSE, stride, attribute.offset
            );
        }

        GL::BufferData(
            GL_ARRAY_BUFFER,
            verticesCount * sizeof(VertexType),
            vertices.data(), 
            GL_STATIC_DRAW
        );

        if(hasIndices){
            GL::BufferData(GL_ELEMENT_ARRAY_BUFFER,
                indicesCount * sizeof(unsigned int),
                indices.data(), 
                GL_STATIC_DRAW
            );
        }

        GL::BindBuffer(GL_ARRAY_BUFFER, 0);
        GL::BindVertexArray(0);
        if (hasIndices && ebo) {
            GL::BindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        }

        WT_CheckLGL();
    }
    
    template<typename VertexType>
    void Model<VertexType>::Bind() {
        GL::BindVertexArray(vao);
        if(!ebo){
            WT_CheckLGL();
            return;
        }
        GL::BindBuffer(GL_ARRAY_BUFFER, vbo);
        if (hasIndices && ebo) {
            GL::BindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        }
    }
    
    template<typename VertexType>
    void Model<VertexType>::Render(){
        if (hasIndices) {
            GL::DrawElements(GL_TRIANGLES, indicesCount, GL_UNSIGNED_INT, (void*)0);
        } else {
            GL::DrawArrays(GL_TRIANGLES, 0, verticesCount);
        }
    }
};
#endif