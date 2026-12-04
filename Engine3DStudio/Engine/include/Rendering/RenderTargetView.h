#pragma once
#include "Engine/Prerequisites.h"

/**
 * @class RenderTargetView
 * @brief Administra las vistas de destino de renderizado.
 *
 * Esta clase permite crear, configurar, utilizar y liberar vistas
 */
class Device;
class DeviceContext;
class Texture2D;
class DepthStencilView;

class
RenderTargetView {
public:
    RenderTargetView() = default;

    ~RenderTargetView() = default;

    /**
    * @brief Inicializa la vista de destino de renderizado utilizando el back buffer.
    *
    * @param device Dispositivo gráfico utilizado para crear la vista.
    * @param backBuffer Textura del búfer trasero que se utilizará como destino.
    * @param Format Formato de los datos de la vista.
    * @return HRESULT Resultado de la operación de inicialización.
    */
    HRESULT
    init(Device& device, Texture2D& backBuffer, DXGI_FORMAT Format);

    /**
     * @brief Inicializa una vista de destino de renderizado a partir de una textura.
     *
     * @param device Dispositivo gráfico utilizado para crear la vista.
     * @param inTex Textura que se utilizará como destino de renderizado.
     * @param ViewDimension Dimensión de la vista de destino.
     * @param Format Formato de los datos de la vista.
     * @return HRESULT Resultado de la operación de inicialización.
     */
    HRESULT
    init(Device& device,
         Texture2D& inTex,
         D3D11_RTV_DIMENSION ViewDimension,
         DXGI_FORMAT Format);

    //acrualiza la vista del destino de renderizado
    void
    update();

    /**
    * @brief Configura y utiliza la vista de destino de renderizado con limpieza de color y profundidad.
    *
    * @param deviceContext Contexto del dispositivo gráfico.
    * @param depthStencilView Vista de profundidad y stencil utilizada durante el renderizado.
    * @param numViews Cantidad de vistas que se utilizarán.
    * @param ClearColor Arreglo de cuatro valores que representa el color de limpieza RGBA.
    */
    void
    render(DeviceContext& deviceContext,
            DepthStencilView& depthStencilView,
            unsigned int numViews,
            const float ClearColor[4]);

    /**
     * @brief Utiliza la vista de destino de renderizado sin especificar parámetros de limpieza.
     *
     * @param deviceContext Contexto del dispositivo gráfico.
     * @param numViews Cantidad de vistas que se utilizarán.
     */
    void
    render(DeviceContext& deviceContext,
            unsigned int numViews);

    //El destructor para liberar los recursos de la vista de destino
    void
    destroy();

    /**
    * @brief Obtiene la vista de destino de renderizado actual.
    *
    * @return Puntero a la interfaz ID3D11RenderTargetView.
    */
    ID3D11RenderTargetView*
        getRenderTargetView() const {
        return m_renderTargetView;
    }

private:
    /**
    * @brief Puntero a la interfaz de la vista de destino de renderizado.
    *
    * Se inicializa como nullptr hasta que se crea el recurso correspondiente.
    */
    ID3D11RenderTargetView* m_renderTargetView = nullptr;
};