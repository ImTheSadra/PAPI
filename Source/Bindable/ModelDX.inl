#ifdef _DX

namespace Pengine::Bindable{
    template<typename VertexType>
    Model<VertexType>::Model(std::vector<VertexType> vertices, std::vector<unsigned int> indices)
    : wt(WT::WatchTower::GetInstance()), gfx(Graphics::GetInstance())
    {Build(vertices, indices);}

    template<typename VertexType>
    Model<VertexType>::Model()
    : wt(WT::WatchTower::GetInstance()), gfx(Graphics::GetInstance())
    {}

    template<typename VertexType>
    Model<VertexType>::~Model(){

    }

    // template<typename VertexType>
    // void Model<VertexType>::Build(const json& _data){
    //     std::vector<VertexType> vertices;
    //     for (auto& v : _data.value("vertices", json::array({}))){
    //         VertexType vertex = VertexType();
    //         vertex.LoadJson(v);
    //         vertices.push_back(vertex);
    //     }
    //     if(vertices.size() == 0)wt.Warn("you are creating an object with no vertex");

    //     std::vector<unsigned int> indices = _data.value("indices", json::array({}));

    //     Build(vertices, indices);
    // }

    template<typename VertexType>
    void Model<VertexType>::Build(std::vector<VertexType> vertices, std::vector<unsigned int> indices){
        verticesCount = (int)vertices.size();
        indicesCount = (int)indices.size();
        hasIndices = !indices.empty();

        #ifdef _EDITOR
        data["vertices"] = json::array();
        for(auto& vertex : vertices){
            data["vertices"].push_back(vertex.ToJson());
        }
        data["indices"] = indices;
        #endif

        auto device = gfx.GetDevice();
        
        D3D11_BUFFER_DESC bufferDesc; 
        bufferDesc.Usage            = D3D11_USAGE_DEFAULT; 
        bufferDesc.ByteWidth        = (UINT)(sizeof(VertexType) * vertices.size()); 
        bufferDesc.BindFlags        = D3D11_BIND_VERTEX_BUFFER; 
        bufferDesc.CPUAccessFlags   = 0; 
        bufferDesc.MiscFlags        = 0;

        D3D11_SUBRESOURCE_DATA InitData; 
        InitData.pSysMem = vertices.data();
        InitData.SysMemPitch = 0; 
        InitData.SysMemSlicePitch = 0;

        GFX_CheckAll(
            device->CreateBuffer(&bufferDesc, &InitData, &buffer), device
        );

        if(hasIndices){
            D3D11_BUFFER_DESC indicesDesc; 
            indicesDesc.Usage           = D3D11_USAGE_DEFAULT;         
            indicesDesc.ByteWidth       = (UINT)(sizeof( unsigned int ) * indices.size()); 
            indicesDesc.BindFlags       = D3D11_BIND_INDEX_BUFFER; 
            indicesDesc.CPUAccessFlags  = 0; 
            indicesDesc.MiscFlags       = 0;

            D3D11_SUBRESOURCE_DATA InitIndicesData; 
            InitIndicesData.pSysMem          = indices.data(); 
            InitIndicesData.SysMemPitch      = 0; 
            InitIndicesData.SysMemSlicePitch = 0; 

            GFX_CheckAll(
                device->CreateBuffer( &indicesDesc, &InitIndicesData, &indexBuffer ),
                device
            ); 
        }

        GFX_CheckBD(device);
    }

    template<typename VertexType>
    void Model<VertexType>::Render(){
        auto ctx = gfx.GetContext();

        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

        if (hasIndices) {
            ctx->DrawIndexed(indicesCount, 0, 0);
        } else {
            ctx->Draw(verticesCount, 0);
        }
    }

    template<typename VertexType>
    void Model<VertexType>::Bind(){
        if(!buffer){
        static bool logged = false;
            if(!logged){
                GFX_CheckBD(gfx.GetDevice());
                wt.Error("Cannot bind Model: Vertex buffer is null");
                logged = true;
            }
            return;
        }

        auto ctx = gfx.GetContext();
        if(!ctx) {
            WT_Error("DirectX context is invalid.");
            return;
        }

        UINT offset = 0, stride = sizeof(VertexType); 
        ctx->IASetVertexBuffers(
            0, 1, buffer.GetAddressOf(),
            &stride, &offset
        );
        if(indexBuffer) ctx->IASetIndexBuffer(indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);
    }
};

#endif