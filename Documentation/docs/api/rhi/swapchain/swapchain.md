# Swapchain

Swapchain valid usage

GetCurrentBackBuffer - may return nullptr if swapchain not valid (width or height is 0 or less)

Present - wont execute its instructions if width or height is 0 or less
flushes the queue

Resize - if width or height 0 or less swapchain becomes not valid, otherwise images recreated
do wait idle on its queue in case images recreated

You cant create swapchain with width or height = 0 or less
Image bind always RenderTarget and TRANSFER DST
FRAMES IN FLIGHT is constant and equal 3
Always windowed
Swapeffect is FLIP DISCARD
Buffer count not defined, usualy its 4 on vulkan and hardcoded 3 on DX
Only one sample, array, mimap
B8G8R8A8_UNORM always format
Do WaitIdle on queue on destroy
Never keep or delete swapchain images, their lifetime is undefined and under swapchain use
You should always resize your swapchain to backbuffer resolution manualy and in time